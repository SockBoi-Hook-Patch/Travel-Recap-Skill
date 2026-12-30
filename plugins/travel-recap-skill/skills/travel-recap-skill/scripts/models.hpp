struct P{double x,y,z;};
struct Face{double depth;int c;vector<V> pt;double w,o;};
struct Model{
 V center; double size,b,c,e,f;vector<Face> fs;
 Model(V v,double sz,double angle,double pitch):center(v),size(sz),b(cos(angle)),c(sin(angle)),e(sin(pitch)),f(cos(pitch)){}
 V proj(P a){return center+V{b*a.x-c*a.y,(c*a.x+b*a.y)*e-a.z*f}*size;}
 void face(vector<P> p,int color,double w=0,double o=1,double off=0){
 Face m={0,color,{},w,o};for(auto a:p){m.pt.push_back(proj(a));m.depth+=((a.x*c+a.y*b)*f+a.z*e)/p.size();}m.depth+=off;fs.push_back(move(m));}
 void rod(P a,P b,int co,double w=1,double off=0){face({a,b},co,w,1,off);}
 void block(double x,double y,double z,double l,double r,double h,int top,int side,int front){
 double a=x-l,A=x+l,u=y-r,U=y+r;
 double j=b>0?U:u,i=c>0?A:a;
 face({{a,j,z},{A,j,z},{A,j,z+h},{a,j,z+h}},side);
 face({{i,u,z},{i,U,z},{i,U,z+h},{i,u,z+h}},front);
 face({{a,u,z+h},{a,U,z+h},{A,U,z+h},{A,u,z+h}},top);}
 void body(double y,double z,vector<V> pp,int color,int dark){
 for(int i=1;i<(int)pp.size();i++){
 auto q=pp[i-1],r=pp[i];
 for(int j=0;j<16;j++){
 auto pt=[&](V a,int j){return P{a.x,y+a.y*cos(j*pi/8),z+a.y*sin(j*pi/8)};};
 face({pt(q,j),pt(q,j+1),pt(r,j+1),pt(r,j)},j>=7?dark:j<2?0xc4d3dd:color);
 }}}
 void draw(){stable_sort(fs.begin(),fs.end(),[](auto&a,auto&b){return a.depth<b.depth;});for(auto &i:fs){
 if(i.w){line(i.pt[0],i.pt[1],i.c,i.w*size,i.o);continue;}
 mt(i.pt[0]);for(auto p:i.pt)lt(p);cairo_close_path(cr);fill(i.c,i.o);
 if(i.o==1){mt(i.pt[0]);for(auto p:i.pt)lt(p);cairo_close_path(cr);stroke(i.c,.8);}}}
 void plane(){
 for(double s:{-1.,1.}){
 face({{22,0,0},{-30,s*78,5},{-39,s*80,6},{-23,0,0}},0xc2d9e6);
 face({{-30,s*78,5},{-39,s*80,6},{-43,s*81,14},{-39,s*81,15}},red);
 rod({9,s*19,3},{-30,s*77,6},0xfefefe,1.5,1);
 face({{-57,0,3},{-83,31*s,5},{-88,31*s,5},{-74,0,3}},0xcfe6ee);
 body(33*s,-3,{{-4,5},{4,7},{19,8},{21,7}},0xff7542,0xe64415);
 rod({21,33*s-6,-1},{21,33*s+6,-1},0x17334a,3);
 }
 body(0,0,{{-88,1},{-54,10},{52,11},{67,10},{76,7.5},{82,3},{83,0}},0xfffdf2,0x93aebe);
 face({{-43,0,10},{-76,0,38},{-87,0,38},{-78,0,5}},0xff652c,0,1,23);
 rod({-68,0,19},{-81,0,28},cream,3,28);
 for(double s:{-1.,1.}){
 rod({73,0,9},{69,7*s,7},navy,4.6,18);
 for(double j=-40;j<63;j+=6)rod({j,8*s,7},{j+.5,8*s,7},0x154367,1.7,12);
 }
 }
 void car(bool van){
 for(double x:{-43.,41.})for(double s:{-1.,1.})block(x,s*27,0,13,5,19,navy,0x142637,navy);
 block(0,0,8,72,30,23,van?0xfeeac8:0x21dcbc,van?0xf49038:0x078e8d,0x0b6160);
 block(van?-10:-6,0,32,van?52:43,28,20,0x102938,0x0b1825,0x2f5d6d);
 block(van?-16:-9,0,52,van?44:30,26,2,van?0xfff5da:0x55fddd,0x68a2bb,0xc5d6ec);
 face({{van?28.:21.,-26,54},{van?28.:21.,26,54},{49,27,32},{49,-27,32}},0x265366,0,1,8);
 for(double s:{-1.,1.}){rod({72,s*17,30},{72,s*26,30},cream,6,30);rod({-71,s*18,29},{-71,s*26,29},red,6,29);rod({-6,s*28,33},{-6,s*28,53},0x73aebd,4,10);}
 }
 void heli(double t){
 for(double s:{-1.,1.}){
 rod({-27,16*s,-16},{46,16*s,-16},0x131b24,4);rod({17,16*s,-16},{24,10*s,0},0xacbec5,3);
 }
 body(0,2,{{-88,3},{-32,8},{-14,17},{23,18},{39,12},{47,2}},0xf45929,0xc82d0b);
 body(0,4,{{24,16},{38,13},{47,6},{48,0}},0x153546,navy);
 face({{-71,0,5},{-87,0,27},{-95,0,27},{-88,0,-8}},0xffac35);
 block(-1,0,15,20,11,10,cream,0xdfeafe,0xa8c3d2);
 for(double s:{-1.,1.}){
 rod({-71,0,6},{-84,s*23,6},cream,5);
 rod({32,0,20},{41,0,12},cream,2,30);
 rod({2,s*15,12},{17,s*15,12},0x0a273e,8,18);
 rod({-49,0,9},{-58,0,9},cream,7,28);
 }
 rod({0,0,24},{0,0,36},navy,4);
 for(int j=0;j<4;j++){
 double a=t*13+j*pi/2;
 for(int k=0;k<4;k++){
 double u=a-.11*k;face({{0,0,36},{71*cos(u),71*sin(u),36},{72*cos(u+.08),72*sin(u+.08),36}},0xc5eff8,0,.55/(1+k),60);}
 rod({64*cos(a),64*sin(a),36},{72*cos(a),72*sin(a),36},gold,4,65);
 double u=2*a+j*pi/2;rod({-86,2,13},{-86+13*cos(u),2,13+13*sin(u)},cream,2.6,26);
 }block(0,0,35,5,5,3,0xffc536,red,red);
 }
 void rig(double t){
 for(double x:{-43.,43.})for(double y:{-32.,32.}){
 rod({x*1.14,y*1.14,0},{x,y,62},0xf6952d,9);rod({x*1.14,y*1.14,0},{-x,y,58},gold,3);rod({x,y,52},{x,-y,0},gold,3);}
 for(double z:{48.,65.})block(0,0,z,63,47,9,0xffae36,0xde5726,0xb64a23);
 block(-31,8,74,25,30,27,0xeff3df,0xc8cfc9,0x6c91a7);
 for(double i:{-40.,-28.,-16.})rod({i,39,90},{i+5,39,90},0x263647,5,5);
 for(double i:{-1.,1.})for(double j:{-1.,1.}){
 auto a=[&](int k,double s){return P{23+i*(16.-2*k),6+j*s*(16.-2*k),74.+k*15};};
 for(int k=0;k<6;k++){rod(a(k,1),a(k+1,1),k%2?cream:0xfe4d22,4);rod(a(k,1),a(k+1,-1),cream,1.6);rod(a(k,1),a(k,-1),red,2.7);}}
 rod({-20,-27,77},{-91,-39,140},gold,6);rod({-32,-23,117},{-91,-39,140},cream,1.5);rod({-91,-39,140},{-91,-39,102},0xaed8dd,1.5);
 block(-54,31,103,32,31,4,0x158881,cream,cream);
 for(double s:{-1.,1.})rod({-54+8*s,20,108},{-54+8*s,42,108},cream,4,60);
 rod({-62,31,108},{-46,31,108},cream,4,60);
 for(int i=0;i<32;i++)rod({-54+23*cos(i*pi/16),31+23*sin(i*pi/16),108},{-54+23*cos((i+1)*pi/16),31+23*sin((i+1)*pi/16),108},gold,1.8,50);
 }
};
void vehicle(int type,V loc,double angle,double size,double t){
 if(size<.015)return;
 glow(loc+V{6,22}*size,90*size,0x000311,.94);
 if(type>=5){
 ring(loc,49*size,0x061923);ring(loc,42*size,0xffbf37);
 string mark[]={"","","","","","R","S","B","W","M","+"};
 text(mark[type],loc.x,loc.y,round(50*size),0,0x03111b);return;
 }
 Model m(loc,size,angle,type==4?.34:1.0+.1*sin(t*1.7));
 if(type==1)m.plane();else if(type==2)m.heli(t);else if(type==4)m.rig(t);else m.car(type==3);m.draw();
 if(type==4){V top=m.proj({23,6,165});glow(top,26*size,red,.6+.34*sin(t*9));ring(top,3*size,cream);}
}
