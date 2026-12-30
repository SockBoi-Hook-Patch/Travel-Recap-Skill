"""Travel-Recap-Skill. Local planning, music analysis, rendering and verification."""
import argparse,os,json,shutil,subprocess as sp,sys,tempfile
from pathlib import Path
from routes import prepare,project
HERE=Path(__file__).resolve().parent
ASSETS=HERE.parent/'assets'
def ff(*cmd):
    return ['ffmpeg','-nostdin','-v','error','-y',*map(str,cmd)]
def build(tmp):
    libs=['cairo.so.2','pangocairo-1.0.so.0','pango-1.0.so.0','gobject-2.0.so.0','yuv.so.0']
    sp.run(['g++','-std=c++17','-O3',str(HERE/'renderer.cpp'),'-o',str(tmp/'draw')]+['-l:lib'+x for x in libs],check=True)
    shutil.copy(ASSETS/'world.txt',tmp/'world.txt')
def render(a,doc,legs,report,tmp):
    import numpy as np
    from rhythm import detect,impulses
    fps=60
    frames=round(a.seconds*fps)
    bpm,offset,y=detect(a.audio,a.start,frames/fps,a.bpm,a.offset)
    period=60/bpm
    grid=np.arange(offset,frames/fps-6.5*period,period)
    n=len(grid)-5
    if n<len(legs):raise ValueError('Too many legs. Increase --seconds or split the itinerary')
    weights=np.array([l['weight'] for l in legs],dtype=float)
    base=min(2,n//len(legs))
    alloc=weights/weights.sum()*(n-base*len(legs))
    durations=np.floor(alloc).astype(int)+base
    durations[np.argsort(-(alloc-np.floor(alloc)))[:n-sum(durations)]]+=1
    boundary=np.r_[4,4+np.cumsum(durations)]
    if a.drop_leg and not 1<=a.drop_leg<=len(legs):raise ValueError('Invalid --drop-leg')
    drop=boundary[a.drop_leg-1] if a.drop_leg else -1
    beats=impulses(grid,y,period,drop)
    hits=np.floor(beats[:,0]*fps+.50000001).astype(int)
    if a.split_july:
        july=next((i for i,l in enumerate(legs) if l['month']>=7),None)
        if not july:raise ValueError('--split-july needs trips in both halves')
        cut=int(hits[boundary[july]])
        if max(cut,frames-cut)>60*fps:raise ValueError('A half exceeds 60s. Remove --split-july for automatic cuts')
        cuts=[0,cut,frames]
    else:
        cuts=[0]
        while frames-cuts[-1]>60*fps:
            candidates=hits[boundary[:-1]]
            limit=cuts[-1]+59*fps
            options=candidates[(candidates>cuts[-1]+30*fps)&(candidates<=limit)]
            cuts.append(int(options[-1] if len(options) else hits[hits<=limit][-1]))
        cuts.append(frames)
    np.savetxt(tmp/'beatmap',np.c_[hits/fps,beats[:,1:]],fmt='%.9f')
    rig=project(doc['rig']) if doc.get('rig') else (0,0)
    rig=(rig[0]+36000*round((legs[0]['track'][0][0]-rig[0])/36000),rig[1])
    language=doc.get('language','en')
    (tmp/'settings').write_text(f"{doc['year']} {period} {a.strength} {drop} {int(bool(doc.get('rig')))} {rig[0]} {rig[1]} {language}")
    with (tmp/'tracks.txt').open('w') as geo,(tmp/'story').open('w') as story:
        for j,l in enumerate(legs):
            print('p'+str(j),len(l['track']),l['kind'],l['km'],0,file=geo)
            for point in l['track']:print(*point,file=geo)
            print(boundary[j],boundary[j+1],l['month'],'p'+str(j),0,0,l['prior'],file=story)
    report.update(bpm=bpm,offset=offset,story_seconds=[round(i/fps,4) for i in cuts],
                  departure_seconds=[int(i)/fps for i in hits[boundary[:-1]]],
                  max_frame_rounding_ms=float(max(abs(hits/fps-beats[:,0]))*1000))
    build(tmp)
    credits=(ASSETS/'credits.txt').read_text().strip()+' '+str(doc.get('credit',''))
    (a.out/'CREDITS.txt').write_text(credits,encoding='utf-8')
    np.savetxt(a.out/'beats.csv',np.c_[beats[:,0],hits,beats[:,1]],header='seconds,frame,strength',comments='',delimiter=',',fmt='%.6f,%d,%.4f')
    outputs=[]
    def encode(target,lo,hi,master=None,lite=False):
        dur=(hi-lo)/fps
        if master:
            args=['-ss',lo/fps,'-t',dur,'-i',master,'-map','0:v','-map','0:a?']
        else:
            args=['-f','rawvideo','-pix_fmt','yuv420p','-s','1080x1920','-framerate',fps,'-i','-']
            if a.audio:
                args+=['-ss',a.start,'-t',dur,'-i',a.audio,'-map','0:v','-map','1:a','-af',f'aresample=48000,apad,atrim=duration={dur},afade=t=in:d=0.045,afade=t=out:st={dur-.18}:d=0.18']
        if lite:args+=['-vf','fps=30,scale=720:1280:flags=lanczos']
        cmd=ff(*args,'-map_metadata','-1','-metadata','comment='+credits,'-t',dur,'-c:v','libx264','-preset','veryfast','-crf',23 if lite else 19,
               '-maxrate','1150k' if lite else '5200k','-bufsize','1900k' if lite else '7800k','-pix_fmt','yuv420p','-c:a','aac','-b:a','112k' if lite else '160k','-movflags','+faststart',target)
        if master:sp.run(cmd,check=True)
        else:
            with (tmp/'stats').open('w') as log,sp.Popen([str(tmp/'draw'),'0',str(frames)],cwd=tmp,stdout=sp.PIPE,stderr=log) as proc:
                try:sp.run(cmd,stdin=proc.stdout,check=True)
                finally:proc.stdout.close()
                if proc.wait():raise RuntimeError((tmp/'stats').read_text()[-350:])
            stats=np.loadtxt(tmp/'stats')
            if len(stats)!=frames or np.min(np.diff(stats[:,1]))<-.0001 or abs(stats[-1,1]-report['km'])>.01:
                raise RuntimeError('Frame or distance check failed')
            if not np.allclose(stats[hits,2],np.minimum(1.36,a.strength*beats[:,1]),atol=.0001):
                raise RuntimeError('Beat check failed')
        stream=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',target]))['streams']
        v=next(x for x in stream if x['codec_type']=='video')
        sound=next((x for x in stream if x['codec_type']=='audio'),None)
        if abs(float(v['duration'])-dur)>.04 or v['width']!=(720 if lite else 1080) or (a.audio and (not sound or abs(float(sound['duration'])-dur)>.06)):
            raise RuntimeError('Media check failed: '+target.name)
        outputs.append(target.name)
    master=a.out/'Recap-Full.mp4'
    encode(master,0,frames)
    for i,(lo,hi) in enumerate(zip(cuts,cuts[1:]),1):
        if len(cuts)>2:encode(a.out/f'Story-{i:02d}.mp4',lo,hi,master)
        if not a.no_lite:encode(a.out/f'Story-{i:02d}-Lite.mp4',lo,hi,master,True)
    report['outputs']=outputs
    (a.out/'render.json').write_text(json.dumps(report,indent=2,ensure_ascii=False),encoding='utf-8')
    print('Verified',outputs)
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('input',type=Path)
    p.add_argument('--out',type=Path,required=True)
    p.add_argument('--audio',type=Path)
    p.add_argument('--seconds',type=float,default=30)
    p.add_argument('--start',type=float,default=0)
    p.add_argument('--bpm',type=float);p.add_argument('--offset',type=float)
    p.add_argument('--strength',type=float,default=1)
    p.add_argument('--drop-leg',type=int)
    p.add_argument('--router')
    p.add_argument('--xyz',type=Path)
    for flag in ['plan','split-july','no-lite']:p.add_argument('--'+flag,action='store_true')
    a=p.parse_args()
    if not (5<=a.seconds<=300 and a.start>=0 and .1<=a.strength<=2 and (a.bpm is None or 45<=a.bpm<=240) and (a.offset is None or 0<=a.offset<=3)):
        p.error('Use 5–300 seconds, positive start, 45–240 BPM, offset 0–3, strength 0.1–2')
    if a.audio and not a.audio.is_file():p.error('Choose a local audio file')
    doc=json.loads(a.input.read_text(encoding='utf-8-sig'))
    os.environ.pop('RECAP_XYZ',None)
    if a.xyz:
        if not a.xyz.is_dir() or not doc.get('credit'):p.error('--xyz needs local tiles and a credit in the itinerary')
        os.environ['RECAP_XYZ']=str(a.xyz.resolve())
    if any(l.get('mode') is None for l in doc['legs']):p.error('Missing mode')
    if doc.get('review') and not a.plan:p.error('Resolve review notes and clear review before rendering')
    legs=prepare(doc,a.router)
    report=dict(year=doc['year'],km=round(sum(l['km'] for l in legs),4),legs=[
        {k:v for k,v in l.items() if k not in ('points','track')} for l in legs],review=doc.get('review',[]))
    a.out.mkdir(parents=True,exist_ok=False)
    (a.out/'plan.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
    print(len(legs),'legs',report['km'],'km. See plan.json for gaps.',flush=True)
    if not a.plan:
        with tempfile.TemporaryDirectory(dir=a.out.resolve()) as tmp:render(a,doc,legs,report,Path(tmp))
if __name__=='__main__':main()
