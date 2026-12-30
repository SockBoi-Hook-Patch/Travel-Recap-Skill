#include "draw.hpp"
#include "models.hpp"
#include <sys/mman.h>
#include <fcntl.h>
extern "C" {
int ARGBToI420(const unsigned char*,int,unsigned char*,int,unsigned char*,int,unsigned char*,int,int,int);
cp cairo_image_surface_create_from_png(const char*);int cairo_surface_status(cp);int cairo_image_surface_get_width(cp);void cairo_fill_preserve(cp);void cairo_paint(cp); cp cairo_get_source(cp);void cairo_pattern_set_filter(cp,int);
}
const int dark=0x03111b,yellow=0xffbf37,blue=0x61ddff,white=0xfffdf5;
double beat,drive; int lastBeat,drop; string year; bool hasRig;
const V center{540,960};
struct View{
 V p=center; double z=1;
 V operator()(V v)const{return center+(v-p)*z;}
};
View tween(View a,View b,V tie,double t){
 if(t<=0)return a;if(t>=1)return b;
 double z=exp(mix(log(a.z),log(b.z),t));
 return {tie-(lerp(a(tie),b(tie),t)-center)*(1/z),z};
}

struct Region{vector<V> ps;double left=1e9,right=-1e9,top=1e9,bottom=-1e9;};
vector<Region> land;
View whole;
const double wrap=36000.;
void earth(View v,bool mini){
 double zoom=v.z;
 int copy=round(v.p.x/wrap);
 for(int w=copy-1;w<=copy+1;w++){
 double dx=wrap*w;
 for(const auto &r:land){
 if((r.left+dx-v.p.x)*zoom>545||(r.right+dx-v.p.x)*zoom<-545||
 (r.top-v.p.y)*zoom>965||(r.bottom-v.p.y)*zoom<-965)continue;
 if((r.right-r.left)*zoom<1.2)continue;
 V prev={-1e9,0};bool first=true;
 for(V pos:r.ps){
 V point=v(pos+V{dx,0});
 if((point-prev).len()<(mini?6:1.4))continue;
 if(first)mt(point);else lt(point);
 first=false;prev=point;
 }
 cairo_close_path(cr);
 col(mini?0x326265:0x194746);cairo_fill_preserve(cr);
 stroke(0x6aa699,mini?3:1.75,.67);
 }}
}
struct Path{
 vector<V> p;vector<double>s;
 double len,mid;int kind=0;
 V lo={1e12,1e12},hi={-1e12,-1e12};
 V pos(double d)const{
 if(d<=0)return p.front();if(d>=len)return p.back();
 int i=upper_bound(s.begin(),s.end(),d)-s.begin();return lerp(p[i-1],p[i],(d-s[i-1])/(s[i]-s[i-1]));
 }
 bool visible(View v)const{
 V a=v(lo),b=v(hi);return !(a.x>W+100||a.y>H+100||b.x<-100||b.y<-100);
 }
 void path(View v,double a,double b,double grain=.64)const{
 if(a>b)swap(a,b);if(b<=0||a>=len||b-a<.0001)return;
 V prev=v(pos(a));mt(prev);
 for(int i=upper_bound(s.begin(),s.end(),a)-s.begin();i<s.size()&&s[i]<b;i++){
 V q=v(p[i]);if(abs(q.x-prev.x)+abs(q.y-prev.y)>grain){lt(q);prev=q;}
 }
 lt(v(pos(b)));
 }
};
map<string,Path>M;
struct Leg{
 double a,b;int m;string key;bool rev;int style;double prior;Path*r;View view;
 V start()const{return rev?r->p.back():r->p.front();}
 V finish()const{return rev?r->p.front():r->p.back();}
};
vector<Leg>A;V sea;
string th[]={"","มกราคม","กุมภาพันธ์","มีนาคม","เมษายน","พฤษภาคม","มิถุนายน","กรกฎาคม","สิงหาคม","กันยายน","ตุลาคม","พฤศจิกายน","ธันวาคม"};
string mode[]={"Car","Flight","Helicopter","Bus","Rig","Train","Boat","Bicycle","Walk","Motorbike","Other"};
vector<double> hits,energy,ghost,ghostPower;
double punch=0,echo=0;
void init(){
 ifstream mapIn("beatmap");double t,g,h,r;
 while(mapIn>>t>>g>>h>>r){
 hits.push_back(round(t*60)/60);energy.push_back(g);ghost.push_back(h);ghostPower.push_back(r);
 }
 lastBeat=int(hits.size())-1;
 ifstream cfg("settings");cfg>>year>>beat>>drive>>drop>>hasRig>>sea.x>>sea.y;
 assert(cfg && lastBeat>4);

 string lang;cfg>>lang;
 if(lang!="th"){
 string names[]={"","January","February","March","April","May","June","July","August","September","October","November","December"};
 copy(names,names+13,th);
 }else{
 string names[]={"รถยนต์","เครื่องบิน","ฮอ","รถบัส","แท่น","รถไฟ","เรือ","จักรยาน","เดิน","มอเตอร์ไซค์","อื่น ๆ"};
 copy(names,names+11,mode);
 }
 ifstream geo("world.txt");int count;
 while(geo>>count){
 Region r;
 for(int j=0;j<count;j++){
 double x,y;geo>>x>>y;
 x*=.1;y=-100*asinh(tan(clamp(y/1000.,-85.05112878,85.05112878)*D))/D;
 r.ps.push_back({x,y});r.left=min(r.left,x);r.right=max(r.right,x);r.top=min(r.top,y);r.bottom=max(r.bottom,y);
 }
 land.push_back(move(r));}
 V low={1e12,1e12},high={-1e12,-1e12};
 ifstream fp("tracks.txt");int n;string k;
 while(fp>>k>>n){
 auto &r=M[k];fp>>r.kind>>r.len>>r.mid;
 for(int i=0;i<n;i++){
 double x,y,d;fp>>x>>y>>d;
 r.lo.x=min(r.lo.x,x);r.hi.x=max(r.hi.x,x);r.lo.y=min(r.lo.y,y);r.hi.y=max(r.hi.y,y);
 if(i&&r.s.back()==d)continue;
 r.p.push_back({x,y});r.s.push_back(d);
 }}
 
 ifstream shots("story");Leg l;
 while(shots>>l.a>>l.b>>l.m>>l.key>>l.rev>>l.style>>l.prior){
 auto &r=M.at(l.key);l.r=&r;V span=r.hi-r.lo;
 double z=min({725/max(.01,span.x),930/max(.01,span.y),82.});
 l.view={(r.lo+r.hi)*.5+V{22/z,-83/z},z};
 
 low.x=min(low.x,r.lo.x);low.y=min(low.y,r.lo.y);high.x=max(high.x,r.hi.x);high.y=max(high.y,r.hi.y);
 A.push_back(l);
 }
 assert(!A.empty() && A.back().b==lastBeat);
 double overview=min({690/max(.01,high.x-low.x),1050/max(.01,high.y-low.y),52.});
 whole={(high+low)*.5+V{0,-83/overview},overview};
 surface=cairo_image_surface_create_for_data((unsigned char*)img,1,W,H,W*4);cr=cairo_create(surface);
 cairo_set_line_cap(cr,1);cairo_set_line_join(cr,1);
}
View camera(int i,double b){
 Leg &a=A[i];View v=a.view;
 V intro=a.start();
 View rig={intro,max(.04,v.z*1.55)};
 if(b<4){
   rig.z*=.92+.08*step(-.4,2.6,b);
   return tween(rig,v,intro,step(2.40,4,b));
 }
 double k=sat((b-a.a)/(a.b-a.a));
 if(a.r->kind==2&&i>0&&A[i-1].r->kind==2) v.z*=1.055;
 v.z*=.966+.034*sm(k);
 if(i>0&&a.r->kind==0&&A[i-1].r->kind==0&&b<a.a+.38&&a.m==A[i-1].m){
  auto &p=A[i-1]; if(abs(log(p.view.z/a.view.z))<1.5)v=tween(p.view,a.view,a.start(),step(a.a-.38,a.a+.38,b));
 }
 if(i+1<A.size()&&a.r->kind==0&&A[i+1].r->kind==0&&b>a.b-.38&&a.m==A[i+1].m){
  auto &n=A[i+1]; if(abs(log(n.view.z/a.view.z))<1.5)v=tween(a.view,n.view,a.finish(),step(a.b-.38,a.b+.38,b));
 }
 if(b>=lastBeat){
   V out=a.finish();
   v=tween(v,View{out,v.z*1.6},out,step(lastBeat,lastBeat+1.6,b));
   v=tween(v,whole,out,step(lastBeat+1.9,lastBeat+5.9,b));
 }
 return v;
}
// Optional local, user-licensed XYZ PNG imagery. Never fetch tiles.
void imagery(View v){
 static const char *root=getenv("RECAP_XYZ");
 if(!root||!*root)return;
 static map<string,cp> cache;
 int z0=clamp(int(round(log2(v.z*wrap/256))),0,18);
 for(int z=max(0,z0-2);z<=z0;z++){
 int count=1<<z;double step=wrap/count;
 int x=floor((v.p.x+wrap/2)/step),y=floor((v.p.y+wrap/2)/step);
 int across=ceil(W/(2*step*v.z)),down=ceil(H/(2*step*v.z));
 for(int j=max(0,y-down);j<=min(count-1,y+down);j++)
 for(int i=x-across;i<=x+across;i++){
 string path=string(root)+fmt("/%d/%d/%d.png",z,(i%count+count)%count,j);
 if(!cache.count(path)){
 if(cache.size()>=180){for(auto &kv:cache)if(kv.second)cairo_surface_destroy(kv.second);cache.clear();}
 cp im=cairo_image_surface_create_from_png(path.c_str());
 if(cairo_surface_status(im)){cairo_surface_destroy(im);im=nullptr;}
 cache[path]=im;
 }
 cp im=cache[path];if(!im)continue;
 V at=v({i*step-wrap/2,j*step-wrap/2});
 double sc=(step*v.z+1)/cairo_image_surface_get_width(im);
 cairo_save(cr);cairo_translate(cr,at.x,at.y);cairo_scale(cr,sc,sc);cairo_set_source_surface(cr,im,0,0);cairo_paint(cr);cairo_restore(cr);
 }
 }
}
void back(View v){
 static View old={{-500,0},0};
 if(old.p.x==v.p.x&&old.p.y==v.p.y&&old.z==v.z){memcpy(img,spacebuf,sizeof img);cairo_surface_mark_dirty(surface);return;}
 box(0,0,W,H,0x072333);earth(v,false);imagery(v);
 double gap=pow(2,round(log2(158/v.z)))*v.z;
 for(double x=fmod(540-v.p.x*v.z,gap);x<W;x+=gap)line({x,0},{x,H},0xb9f7ef,1,.09);
 for(double y=fmod(960-v.p.y*v.z,gap);y<H;y+=gap)line({0,y},{W,y},0xb9f7ef,1,.09);
 glow({460,895},880,0x44ba9e,.12);
 cairo_surface_flush(surface);memcpy(spacebuf,img,sizeof img);old=v;
}
double smooth(double t){
 double f=.155;t=sat(t);return t<f?t*t/(2*f*(1-f)):t>1-f?1-(1-t)*(1-t)/(2*f*(1-f)):(t-f/2)/(1-f);
}
void previous(View v,int i,bool small){
 vector<const Path*>shown;
 set<string>seen;
 for(int j=0;j<i;j++){
 auto &a=A[j];string k=a.key;
 
 if(!seen.insert(k).second||!a.r->visible(v))continue;
 shown.push_back(a.r);
 }
 double dash[]={small?4.:12.,small?3.:9.};
 for(bool air:{true,false}){
 if(air)cairo_set_dash(cr,dash,2,0);
 for(int pass:{0,1}){
 for(auto p:shown)if((p->kind==1||p->kind==2)==air)p->path(v,0,p->len,small?1.2:1.05);
 stroke(pass?(air?blue:yellow):dark,small?(pass?12.:21.):(pass?4.8+3.3*step(1.25,.85,v.z):8.5+3.0*step(1.25,.85,v.z)),pass?(small?.99:.83):.72);}
 cairo_set_dash(cr,nullptr,0,0);}
}
void current(View v,Leg&a,double d,bool small){
 Path&r=*a.r;double from=a.rev?r.len:0;
 int tint=(r.kind==1||r.kind==2)?blue:yellow;
 if(small){r.path(v,from,d);stroke(tint,15);ring(v(r.pos(d)),37,dark);ring(v(r.pos(d)),24,white);return;}
 for(int j=0;j<3;j++){
 r.path(v,from,d,.45);stroke(j==0?dark:j==1?tint:white,j==0?13+5*punch:j==1?8.4+4.2*punch:2.25+2.8*punch,j==0?.88:1);
 }
 V p=v(a.start());ring(p,9,dark);ring(p,6,tint);
 if(r.mid>0)if(d>=r.mid){p=v(r.pos(r.mid));ring(p,10,dark);ring(p,7,tint);ring(p,3,dark);}
}
void platform(View v,double t,double b,int i){
 V q=v(sea);
 if(q.x>W+240||q.y>H+260||q.x<-240||q.y<-230)return;
 double sz=.62+.30*step(1.55,3.26,v.z)+1.62*step(3.3,9.5,v.z);
 if(b>lastBeat+4)sz=mix(sz,.74,step(lastBeat+4,lastBeat+5,b));
 cairo_save(cr);cairo_translate(cr,q.x,q.y);cairo_scale(cr,1,.32);
 for(int j=0;j<4;j++){
 double u=fmod(.29*t+j*.25,1.);
 ring({0,0},sz*(69+80*u),0x98d8db,2.5*sz,.39*(1-u));
 }
 if(b<4||b>=lastBeat){
 double f=b<4?b-floor(b):sat(b-lastBeat);
 ring({0,0},sz*(60+100*(1-pow(1-f,2))),blue,sz*3.6,b>=0?.9*(1-f):0.);
 }
 ring({0,0},63*sz,0x051827,0,.5);cairo_restore(cr);
 vehicle(4,q,-.24,sz,t);
}
void odometer(double d,double final){
 string s=km(d);double x=mix(65,540-((s.size()-.60)*68+116)*.5,final),h=mix(379,353,final);
 for(char c:s){
 double w=c==','?27:68;text(string(1,c),x+w*.5,h,109,0,white);x+=w;
 }
 text("km",x+11,h+17,53,0,yellow,0);
}
void overlay(int i,double b,double t,double d,double total){
 auto &a=A[i];int modeId=a.r->kind;
 double final=step(lastBeat+1.9,lastBeat+4.8,b),alpha=1-final;
 fade(0,596,0x02101a,.96);fade(1920,mix(1700,1570,final),dark,mix(.48,1.,final));
 if(final>.05){
  fade(0,465,dark,final);
  for(int side=0;side<2;side++){
   double x=side?1080:0,dx=side?-168:168;
   cp p=cairo_pattern_create_linear(x,0,x+dx,0);
   stop(p,0,dark,final);stop(p,.6,dark,final);stop(p,1,dark,0);
   cairo_set_source(cr,p);cairo_rectangle(cr,min(x,x+dx),0,abs(dx),1920);cairo_fill(cr);cairo_pattern_destroy(p);
  }
  fade(1920,1500,dark,final);
 }
 text(th[a.m]+"  "+year,70,276,47,3,white,0,alpha);
 text(year,540,261,43,0,white,.5,final);
 cairo_save(cr);
 double scale=1+.037*punch;
 cairo_translate(cr,67,375);cairo_scale(cr,scale,scale);cairo_translate(cr,-67,-375);
 odometer(total,final); cairo_restore(cr);
 if(alpha>0){
 int ink=(modeId==1||modeId==2)?blue:yellow;
 text(mode[modeId],1004,280,43,3,ink,1,alpha);
 double x=1004-label(mode[modeId],43,3,white).w-66;
 if(alpha>.05)vehicle(modeId,{x,284},-.25,alpha*(modeId==1?.49:.56),t);
 double w=18,gap=6,left=1004-12*(w+gap)+gap;
 double u=sat((b-a.a)/double(a.b-a.a));int first=i,last=i;
 while(first>0&&A[first-1].m==a.m)first--;
 while(last+1<A.size()&&A[last+1].m==a.m)last++;
 double portion=sat((b-A[first].a)/double(A[last].b-A[first].a));
 for(int m=1;m<=12;m++){
  double x0=left+(m-1)*(w+gap);
  box(x0,373,w,7,white,.28*alpha);
  if(m==a.m){box(x0,373-6*punch,w,7+12*punch,yellow,(.18+.77*punch)*alpha);}
  box(x0,373,w*(m<a.m?1:m>a.m?0:portion),7,yellow,alpha);
 }
 if(alpha>.9){
 cairo_save(cr);
 V anchor={886,1450};ring(anchor,121,0x041824,0,.96);
 cairo_arc(cr,anchor.x,anchor.y,116,0,2*pi);cairo_clip(cr);
 cairo_translate(cr,anchor.x,anchor.y);cairo_scale(cr,.20,.20);cairo_translate(cr,-540,-960);
 View nav=whole;nav.z*=.77;earth(nav,true);
 if(alpha>.26){previous(nav,i,true);current(nav,a,d,true);}
 cairo_restore(cr);}
 }
}

double progress(Leg &a,double b){
 auto &r=*a.r;
 double p=sat((b-a.a)/(a.b-a.a));
 if(r.mid>0){
 return p<.5?2*p*r.mid:r.mid+(r.len-r.mid)*(2*p-1);
 }
 return p*r.len;
}
double frame(double t){
 int k=upper_bound(hits.begin(),hits.end(),t+1e-7)-hits.begin()-1;
 double phase=k<0?(t-hits[0])/beat:k==lastBeat?(t-hits[k])/beat:(t-hits[k])/(hits[k+1]-hits[k]);
 double b=k<0?phase:k+max(0.,phase);
 int i=0;while(i+1<A.size()&&b>=A[i].b)i++;
 auto &a=A[i];auto &r=*a.r; View v=camera(i,b);
 double e=k<0?0:min(1.36,energy[k]*drive),p=sat(phase),q=1-p;
 punch=e*exp(-5.2*max(0.,phase))*q;
 echo=k>=0&&k<lastBeat&&t>=ghost[k]?ghostPower[k]*exp(-17*(t-ghost[k])):0;
 double vel=mix(p,1-pow(q,4)*(1+4*p),min(.68,.20+.51*e));
 double dist=progress(a,k<0?b:k+vel),d=a.rev?r.len-dist:dist;
 double bump=(.042*punch+.009*echo)*(k%4==0?1.22:.87);
 if(k==drop)bump*=1.48;
 v.z*=1+bump;
 back(v);previous(v,i,false);current(v,a,d,false);
 int tint=(r.kind==1||r.kind==2)?blue:yellow;
 if(k>=0&&k<4){V start=v(a.start());glow(start,165,tint,.23+.55*punch);ring(start,26+115*(1-q*q),tint,6,q);ring(start,14,white);}
 if(k>=4&&k<lastBeat){
  double past=progress(a,k),len=dist-past;
  for(int pass=0;pass<3;pass++){
   double tail=dist-len*(1-.23*pass);
   r.path(v,a.rev?r.len-tail:tail,d,.48);
   stroke(pass==2?white:tint,pass==0?31:pass==1?15:5,(pass==0?.22:pass==1?.71:.98)*(.32+.68*q));
  }
  V base=v(r.pos(a.rev?r.len-past:past));
  double life=1-pow(q,2.3);
  double rad=(k%4==0?154:117)*(.67+.36*e);
  glow(base,rad*1.3,tint,punch*.75);
  ring(base,19+rad*life,tint,3+4*q,q*(.52+.5*e));
  ring(base,12+rad*.74*life,white,4,q*q*.92);
  ring(base,8,tint,0,q*.85);
  glow(v(r.pos(d)),106,tint,.16+.54*punch+.56*echo);
 }
 if(hasRig)platform(v,t,b,i);
 if(b>lastBeat&&b<lastBeat+2.8){
  double f=sat((b-lastBeat)/2.8);
  ring(v(a.finish()),30+f*300,blue,4,.74*(1-f));
 }
 V pt=v(r.pos(d));double db=min(1.7,(r.kind?33.:25.)/v.z);
 V dir=(r.pos(d+db)-r.pos(d-db))*(a.rev?-1.:1.);
 if(!r.kind){for(double factor:{.33,.7,1.4,1.85})dir=dir+(r.pos(d+db*factor)-r.pos(d-db*factor))*(a.rev?-1.:1.);}
 double ang=atan2(dir.y,dir.x);
 double show=step(3.7,4,b)*step(lastBeat+.23,lastBeat-.07,b)*(1+.19*punch+.064*echo);
 int kind=r.kind;
 if(show>0){
 if(kind==2&&hasRig){
 double f=step(150,0,(v(r.pos(d))-v(sea)).len());
 pt=pt+V{-47,-94}*f;
 }
 if(kind==0)pt.y+=8;
 vehicle(kind,pt,ang,(kind==1?.82:kind==2?.9:.68)*show,t);
 }
 overlay(i,b,t,d,a.prior+dist);cairo_surface_flush(surface);
 return a.prior+dist;
}
unsigned char buf[W*H*3/2];
int main(int argc,char**argv){
 init();
 if(argc!=3)return 2;
 int l=atoi(argv[1]),h=atoi(argv[2]);
 for(int j=l;j<h;j++){
 double result=frame(double(j)/60);
 fprintf(stderr,"%d %.6f %.6f %.6f\n",j,result,punch,echo);
 ARGBToI420((unsigned char*)img,W*4,buf,W,buf+W*H,W/2,buf+W*H*5/4,W/2,W,H);
 if(fwrite(buf,1,sizeof buf,stdout)!=sizeof buf)return 1;
 }
}
