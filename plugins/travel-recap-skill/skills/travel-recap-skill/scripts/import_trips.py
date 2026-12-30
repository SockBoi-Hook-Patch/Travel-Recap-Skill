"""Extract candidates locally. No network, uploads or interpolation of missing trips."""
import argparse,csv,datetime as dt,json,re
from pathlib import Path
from zoneinfo import ZoneInfo

def point(p):
    if isinstance(p,dict):
        if 'latitudeE7' in p:return [p['longitudeE7']/1e7,p['latitudeE7']/1e7]
        if 'latLng' in p:return point(p['latLng'])
        if 'lat' in p:return [float(p['lon']),float(p['lat'])]
        return point(p.get('point') or p.get('placeLocation'))
    if isinstance(p,str):
        y,x=map(float,re.findall(r'-?\d+(?:\.\d+)?',p)[:2])
        return [x,y]
    if isinstance(p,(list,tuple)):return p[:2]
    raise ValueError('No coordinates')

def mode(v):
    v=str(v).upper()
    for word,name in [('MOTORCY','motorbike'),('MOTORBI','motorbike'),('HELI','heli'),('FLY','plane'),('FLIGHT','plane'),('PLANE','plane'),('BUS','bus'),('PASSENGER_VEHICLE','car'),('PASSENGER VEHICLE','car'),('CAR','car'),('DRIV','car'),('WALK','walk'),('FOOT','walk'),('CYCL','bike'),('BIKE','bike'),('TRAIN','train'),('TRANSIT','other'),('RAIL','train'),('SUBWAY','train'),('FERRY','boat'),('SHIP','boat'),('BOAT','boat'),('SAIL','boat')]:
        if word in v:return name
    return 'other'

def convert(file,year,tz):
    legs=[];issues=[];visits=0;excluded=0
    def add(t,v,points,src,km=None):
        nonlocal excluded
        if not t:raise ValueError('Date missing')
        date=dt.datetime.fromisoformat(str(t).replace('Z','+00:00'))
        if tz and date.tzinfo:date=date.astimezone(ZoneInfo(tz))
        if date.year!=year:excluded+=1;return
        pts=[point(p) for p in points]
        if len(pts)<2:raise ValueError('Needs two points')
        leg=dict(date=str(date.date()),mode=mode(v),route=pts,source=src)
        if km and float(km)>0:leg['km']=float(km)
        if leg['mode']=='other' or len(pts)==2 and leg['mode'] not in ('plane','heli'):
            issues.append(f"Review mode or geometry on {date.date()} ({src})")
        legs.append(leg)
    if file.suffix.lower()=='.gpx':
        import xml.etree.ElementTree as ET
        root=ET.parse(file).getroot()
        for i,seg in enumerate(root.findall('.//{*}trkseg'),1):
            try:
                pts=seg.findall('{*}trkpt')
                add(pts[0].findtext('{*}time'),None,[[float(p.attrib['lon']),float(p.attrib['lat'])] for p in pts],'gpx')
            except Exception as e:issues.append(f'GPX segment {i}: {e}')
    elif file.suffix.lower()=='.csv':
        with file.open(encoding='utf-8-sig',newline='') as stream:rows=list(csv.DictReader(stream))
        for i,r in enumerate(rows,2):
            try:
                pts=json.loads(r['route']) if r.get('route') else [[float(r[k+'_lon']),float(r[k+'_lat'])] for k in ('from','to')]
                add(r['date'],r['mode'],pts,'csv',r.get('km'))
            except Exception as e:issues.append(f'Row {i}: {e}')
    else:
        raw=json.loads(file.read_text(encoding='utf-8-sig'))
        segments=raw if isinstance(raw,list) else raw.get('semanticSegments') or raw.get('timelineObjects') or raw.get('features') or []
        if not segments:issues.append('Unrecognized or empty file. Raw records require trip grouping.')
        for i,s in enumerate(segments,1):
            try:
                if s.get('type')=='Feature':
                    a=s.get('properties') or {}
                    if s['geometry']['type']!='LineString':raise ValueError('Only LineString supported')
                    add(a.get('date') or a.get('startTime'),a.get('mode'),s['geometry']['coordinates'],'geojson',a.get('km'))
                    continue
                if 'visit' in s or 'placeVisit' in s:visits+=1;continue
                a=s.get('activity') or s.get('activitySegment') or {}
                t=s.get('startTime') or a.get('duration',{}).get('startTimestamp')
                if not t and a.get('duration',{}).get('startTimestampMs'):
                    t=dt.datetime.fromtimestamp(int(a['duration']['startTimestampMs'])/1000,dt.timezone.utc).isoformat()
                v=(a.get('topCandidate') or {}).get('type') or a.get('activityType')
                meters=a.get('distanceMeters') or a.get('distance') or 0
                pts=s.get('timelinePath') or (a.get('simplifiedRawPath') or {}).get('points') or []
                if len(pts)<2:pts=[a.get('start') or a.get('startLocation'),a.get('end') or a.get('endLocation')]
                add(t,v,pts,'timeline',float(meters)/1000)
            except Exception as e:issues.append(f'Segment {i}: {e}')
    return dict(year=year,legs=sorted(legs,key=lambda x:x['date']),review=issues,visits_skipped=visits,other_years_skipped=excluded)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('file',type=Path);p.add_argument('--year',type=int,required=True)
    p.add_argument('--tz');p.add_argument('--out',type=Path,required=True)
    a=p.parse_args()
    doc=convert(a.file,a.year,a.tz)
    with a.out.open('x',encoding='utf-8') as f:json.dump(doc,f,ensure_ascii=False,indent=2)
    print('Candidates',len(doc['legs']),'review notes',len(doc['review']))
