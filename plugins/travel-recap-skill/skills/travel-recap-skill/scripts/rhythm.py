"""Estimate a steady beat, then lock the picture to local attacks."""
import subprocess as sp
import numpy as np
from scipy.ndimage import gaussian_filter1d
from scipy.signal import correlate

def detect(audio, start, seconds, bpm, offset):
    if not audio:
        return bpm or 120, 0.1 if offset is None else offset, None
    out = sp.check_output(['ffmpeg','-v','error','-nostdin','-ss',str(start),'-i',str(audio),
                           '-t',str(seconds),'-ac','1','-ar','16000','-f','f32le','-'])
    x=np.frombuffer(out,'<f4')
    if len(x)/16000 < seconds-.03:
        raise ValueError('Audio too short for selected start and duration')
    if np.max(np.abs(x))<1e-5:
        raise ValueError('Silent audio. Omit --audio for a silent preview')
    z=np.lib.stride_tricks.sliding_window_view(np.pad(x,256),512)[::32]
    mag=np.abs(np.fft.rfft(z*np.hanning(512).astype('f'))).astype('f')
    amp=np.linalg.norm(mag[:,1:5],axis=1)
    def norm(y):
        return y/max(1e-6,np.percentile(y,99.5))
    def flux(m):
        a=np.log1p(m*2)
        return norm(gaussian_filter1d(np.maximum(0,a-np.roll(a,4,axis=0)).sum(1),1.6))
    bass=norm(gaussian_filter1d(np.maximum(0,amp-np.roll(amp,6)),1.9))
    y=.38*bass+.35*flux(mag[:,45:])+.27*flux(mag[:,5:45])
    if not bpm:
        q=np.maximum(y-np.median(y),0)
        ac=correlate(q,q,method='fft')[len(q)-1:]
        guess=np.arange(80,171,.05)
        score=sum(np.interp(n*30000/guess,np.arange(len(ac)),ac)/np.sqrt(n) for n in range(1,9))
        bpm=round(float(guess[score.argmax()]),2)
        if abs(bpm-round(bpm))<.16:
            bpm=round(bpm)
    if offset is None:
        period=30000/bpm
        phase=np.arange(int(period))
        times=phase[:,None]+period*np.arange(int(len(y)/period))
        strength=np.interp(times,np.arange(len(y)),y).mean(axis=1)
        offset=max(0,phase[strength.argmax()]*.002-.005)
    return bpm, float(offset), y

def impulses(grid,y,period,drop):
    def closest(t,window):
        if y is None:
            return t,0
        lo=max(0,round((t-window)*500))
        hi=min(len(y),round((t+window)*500)+1)
        j=lo+y[lo:hi].argmax()
        return (max(0,j*.002-.005) if y[j]>.28 else t),y[j]
    rows=[]
    for k,t in enumerate(grid):
        at,p=closest(t,.023)
        sub,extra=closest(t+.5*period,.022)
        power=min(1,.15+.89*p+.09*(k%2==0)+.12*(k%4==0)) if y is not None else .62
        if k%16==0 or k==4: power=max(power,.82)
        if k in (drop,len(grid)-1): power=1.2
        rows.append([at,power,sub,np.clip((extra-.25)*1.85,0,1)])
    return np.array(rows)
