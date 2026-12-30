#include<bits/stdc++.h>
using namespace std;
using cp=void*;
extern "C" {
cp cairo_image_surface_create(int,int,int);cp cairo_image_surface_create_for_data(unsigned char*,int,int,int,int); cp cairo_create(cp);void cairo_destroy(cp);void cairo_surface_destroy(cp);void cairo_surface_mark_dirty(cp);void cairo_surface_flush(cp);void cairo_set_source_rgba(cp,double,double,double,double);void cairo_set_source_surface(cp,cp,double,double);void cairo_set_source(cp,cp);void cairo_paint_with_alpha(cp,double);void cairo_clip(cp);void cairo_move_to(cp,double,double); void cairo_line_to(cp,double,double);void cairo_set_line_width(cp,double);void cairo_stroke(cp);void cairo_fill(cp);void cairo_new_path(cp);void cairo_close_path(cp);void cairo_arc(cp,double,double,double,double,double);void cairo_rectangle(cp,double,double,double,double);void cairo_save(cp);void cairo_restore(cp);void cairo_translate(cp,double,double);void cairo_scale(cp,double,double);void cairo_rotate(cp,double);void cairo_set_line_cap(cp,int);void cairo_set_line_join(cp,int); void cairo_set_dash(cp,const double*,int,double);int cairo_surface_write_to_png(cp,const char*);cp cairo_pattern_create_linear(double,double,double,double); cp cairo_pattern_create_radial(double,double,double,double,double,double); void cairo_pattern_add_color_stop_rgba(cp,double,double,double,double,double);void cairo_pattern_destroy(cp);cp pango_cairo_create_layout(cp);void pango_cairo_show_layout(cp,cp);cp pango_font_description_from_string(const char*);void pango_layout_set_font_description(cp,cp);void pango_layout_set_text(cp,const char*,int);void pango_layout_get_pixel_size(cp,int*,int*);void pango_font_description_free(cp);void g_object_unref(cp);
}
const double pi=M_PI,D=pi/180; const int W=1080,H=1920;
const int cream=0xfff9e7, ice=0xa8e5ed, mint=0x4affd9,sky=0x6dcfff,gold=0xffc25b,red=0xff704e,navy=0x041322;
using U=unsigned;cp cr,surface;U img[H][W],spacebuf[H][W];
double sat(double f){return min(1.,max(0.,f));} double sm(double f){f=sat(f);return f*f*(3-2*f);}double mix(double a,double b,double t){return a+(b-a)*t;}
double step(double a,double b,double t){return sm((t-a)/(b-a));}
string fmt(const char*f,...){char buf[300];va_list l;va_start(l,f);vsprintf(buf,f,l);va_end(l);return buf;}
string km(double n){string s=to_string((int)round(n));if(s.size()>3)s.insert(s.size()-3,",");return s;}
struct V{double x=0,y=0;V operator+(V b)const{return{x+b.x,y+b.y};}V operator-(V b)const{return{x-b.x,y-b.y};}V operator*(double a)const{return{x*a,y*a};} double len()const{return hypot(x,y);} };
V lerp(V a,V b,double t){return a+(b-a)*t;}
void col(int c,double a=1){cairo_set_source_rgba(cr,(c>>16&255)/255.,(c>>8&255)/255.,(c&255)/255.,sat(a));}
void mt(V v){cairo_move_to(cr,v.x,v.y);}void lt(V v){cairo_line_to(cr,v.x,v.y);}
void stroke(int c,double w=1,double a=1){col(c,a);cairo_set_line_width(cr,w);cairo_stroke(cr);}
void fill(int c,double a=1){col(c,a);cairo_fill(cr);}
void line(V a,V b,int c,double w=1,double o=1){mt(a);lt(b);stroke(c,w,o);}
void box(double x,double y,double w,double h,int c,double o=1){cairo_rectangle(cr,x,y,w,h);fill(c,o);}
void ring(V a,double r,int c,double w=0,double o=1){if(r<=0)return;cairo_arc(cr,a.x,a.y,r,0,2*pi);if(w)stroke(c,w,o);else fill(c,o);}
void poly(vector<V> pts,int c,double alpha=1){mt(pts[0]);for(auto p:pts)lt(p);cairo_close_path(cr);fill(c,alpha);}
void stop(cp p,double q,int c,double a){cairo_pattern_add_color_stop_rgba(p,q,(c>>16&255)/255.,(c>>8&255)/255.,(c&255)/255.,sat(a));}
void glow(V a,double r,int c,double o=1){cp p=cairo_pattern_create_radial(a.x,a.y,0,a.x,a.y,r);stop(p,0,c,o);stop(p,.4,c,o*.32);stop(p,1,c,0);cairo_set_source(cr,p);cairo_rectangle(cr,a.x-r,a.y-r,2*r,2*r);cairo_fill(cr);cairo_pattern_destroy(p);}
void fade(double y,double e,int c,double op){cp p=cairo_pattern_create_linear(0,y,0,e);stop(p,0,c,op);stop(p,.31,c,op*.91);stop(p,.65,c,op*.46);stop(p,1,c,0);cairo_set_source(cr,p);cairo_rectangle(cr,0,min(y,e),W,abs(y-e));cairo_fill(cr);cairo_pattern_destroy(p);}
string fonts[]={"DM Sans Bold","DM Mono","Bebas Neue","Noto Sans Thai Bold","Noto Sans Thai","Barlow Condensed Bold"};
struct Label{cp s;int w,h;};
map<string,Label>cache;
Label label(string s,int size,int font,int color){
 string k=fmt("%d/%d/%d/",font,size,color)+s;if(cache.count(k))return cache[k];
 cp l=pango_cairo_create_layout(cr),f=pango_font_description_from_string((fonts[font]+" "+to_string(size)+"px").c_str());pango_layout_set_font_description(l,f);pango_layout_set_text(l,s.c_str(),-1);int w,h;pango_layout_get_pixel_size(l,&w,&h);
 cp ss=cairo_image_surface_create(0,w+20,h+20),q=cairo_create(ss);cairo_translate(q,10,10);cairo_set_source_rgba(q,(color>>16&255)/255.,(color>>8&255)/255.,(color&255)/255.,1);pango_cairo_show_layout(q,l);cairo_destroy(q);pango_font_description_free(f);g_object_unref(l);
 return cache[k]={ss,w,h};
}
double text(string s,double x,double y,int size,int font=0,int c=cream,double anchor=.5,double alpha=1,double maxw=2000,double scale=1){
 if(alpha<=0||s.empty())return 0;
 Label l=label(s,size,font,c);double z=min(scale,maxw/max(1,l.w));double xx=x-anchor*l.w*z;
 cairo_save(cr);cairo_translate(cr,round(xx),round(y-l.h*z*.5));cairo_scale(cr,z,z);cairo_rectangle(cr,-10,-10,l.w+20,l.h+20);cairo_clip(cr);cairo_set_source_surface(cr,l.s,-10,-10);cairo_paint_with_alpha(cr,sat(alpha));cairo_restore(cr);return l.w*z;
}
