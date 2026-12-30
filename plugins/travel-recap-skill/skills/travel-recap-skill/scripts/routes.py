"""Convert chronological legs to Mercator map tracks with cumulative distances."""
import datetime as dt
from math import degrees,radians,sin,cos,asinh,tan,hypot,asin,sqrt,isfinite
import json
from urllib.request import urlopen
from urllib.parse import urlsplit

MODES=['car','plane','heli','bus',None,'train','boat','bike','walk','motorbike','other']
def arc(a,b):
    from math import acos,atan2,ceil
    def xyz(p):
        lon,lat=map(radians,p)
        return cos(lat)*cos(lon),cos(lat)*sin(lon),sin(lat)
    u,v=xyz(a),xyz(b)
    w=acos(max(-1,min(1,sum(x*y for x,y in zip(u,v)))))
    if w<.001:return [a,b]
    if w>3.14159:raise ValueError('Specify a waypoint for antipodal flights')
    steps=max(2,ceil(w*150))
    pts=[]
    for i in range(steps+1):
        t=w*i/steps
        x,y,z=[k*sin(w-t)+j*sin(t) for k,j in zip(u,v)]
        pts.append([degrees(atan2(y,x)),degrees(atan2(z,hypot(x,y)))])
    return pts

def project(pt):
    lon,lat=pt
    if not (-180<=lon<=180 and -85.05112878<=lat<=85.05112878):
        raise ValueError('Point outside Web Mercator limits. Use [longitude,latitude]')
    merc=lambda t:degrees(asinh(tan(radians(t))))
    return lon*100,-merc(lat)*100

def distance(a,b):
    x,y=map(radians,a)
    u,v=map(radians,b)
    return 12742.0176*asin(sqrt(min(1,sin((y-v)/2)**2+cos(y)*cos(v)*sin((x-u)/2)**2)))

def road(points,router):
    if not router or urlsplit(router).hostname not in ('localhost','127.0.0.1','::1') or urlsplit(router).scheme!='http':
        raise ValueError('Supply road geometry or start a local OSRM driving server and set --router http://127.0.0.1:5000')
    coords=';'.join(f'{float(x):.7f},{float(y):.7f}' for x,y in points)
    url=router.rstrip('/')+'/route/v1/driving/'+coords+'?overview=full&geometries=geojson'
    with urlopen(url,timeout=25) as f:
        r=json.load(f)['routes'][0]
    return r['geometry']['coordinates'],r['distance']/1000

def prepare(doc,router):
    year=int(doc['year'])
    legs=[]
    if doc.get('rig') is not None: project(doc['rig'])
    total=0
    for n,a in enumerate(doc['legs'],1):
        date=dt.date.fromisoformat(a['date'])
        if date.year!=year or (legs and date.isoformat()<legs[-1]['date']):
            raise ValueError(f'Leg {n} is outside year or out of order')
        mode=a['mode']
        kind=MODES.index(mode)
        km=a.get('km')
        src=a.get('source','geometry' if not kind else 'direct')
        if 'reverse_of' in a:
            ref=a['reverse_of']
            if not isinstance(ref,int) or not 1<=ref<n or legs[ref-1]['mode']!=mode:
                raise ValueError(f'Invalid reverse_of at {n}')
            prev=legs[ref-1]
            pts=prev['points'][::-1]
            src='reverse estimate of '+str(ref)
            if km is None: km=prev['km']
        else:
            pts=a.get('route',[])
            if len(pts)<2:raise ValueError(f'Leg {n} needs two or more points')
            for pt in pts: project(pt)
            if kind in (0,3,9) and (len(pts)==2 or a.get('via')):
                pts,km=road(pts,router)
                src='OSRM'
        if mode in ('plane','heli') and len(pts)==2:
            pts=arc(*pts)
        track=[]
        d=0
        for j,pt in enumerate(pts):
            if j:
                gap=distance(pts[j-1],pt)
                if gap<1e-8:continue
                d+=gap
            u,v=project(pt)
            prevx=track[-1][0] if track else legs[-1]['track'][-1][0] if legs else u
            u+=36000*round((prevx-u)/36000)
            track.append((u,v,d))
        if d<=0:raise ValueError(f'Zero length at leg {n}')
        if km is None:km=d
        if not isfinite(km) or km<=0:raise ValueError(f'Invalid distance at {n}')
        track=[(x,y,v*km/d) for x,y,v in track]
        gap=distance(legs[-1]['points'][-1],pts[0]) if legs else 0
        legs.append(dict(date=date.isoformat(),month=date.month,mode=mode,kind=kind,points=pts,
                         track=track,prior=total,km=km,gap_km=round(gap,3),source=src,
                         weight=float(a.get('weight',1))))
        total+=km
    if not legs: raise ValueError('Empty itinerary')
    if not all(0<a['weight']<=100 for a in legs):raise ValueError('Invalid weight')
    return legs
