// Offline furry pet renderer: SDF surfaces + strand fur, written as separate RGBA layers.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct{float x,y,z;}V;
#define I static inline
I V v(float a,float b,float c){V r={a,b,c};return r;}
I V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);} I V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
I V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);} I V had(V a,V b){return v(a.x*b.x,a.y*b.y,a.z*b.z);}
I float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} I float len(V a){return sqrtf(dot(a,a));}
I V nrm(V a){return mul(a,1/(len(a)+1e-9f));} I V mix(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}
I V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
I float cl(float x){return x<0?0:x>1?1:x;} I float ss(float a,float b,float x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
I float smin(float a,float b,float k){float h=fmaxf(k-fabsf(a-b),0)/k;return fminf(a,b)-h*h*k*.25f;}
I float smax(float a,float b,float k){return -smin(-a,-b,k);}
I float ell(V p,V r){V q=v(p.x/r.x,p.y/r.y,p.z/r.z);float k0=len(q);V w=v(q.x/r.x,q.y/r.y,q.z/r.z);return k0*(k0-1)/(len(w)+1e-6f);}
I float cap(V p,V a,V b,float r1,float r2,float*t){V pa=sub(p,a),ba=sub(b,a);float h=cl(dot(pa,ba)/dot(ba,ba));if(t)*t=h;return len(sub(pa,mul(ba,h)))-(r1+(r2-r1)*h);}
I float hs(int x,int y,int z){unsigned h=x*374761393u+y*668265263u+z*2147483647u;h=(h^(h>>13))*1274126177u;return ((h^(h>>16))&0xffffff)/16777216.f;}
static float noise(V p){int X=floorf(p.x),Y=floorf(p.y),Z=floorf(p.z);float f=p.x-X,g=p.y-Y,h=p.z-Z;f=f*f*(3-2*f);g=g*g*(3-2*g);h=h*h*(3-2*h);
#define L(a,b,t) ((a)+((b)-(a))*(t))
 return L(L(L(hs(X,Y,Z),hs(X+1,Y,Z),f),L(hs(X,Y+1,Z),hs(X+1,Y+1,Z),f),g),L(L(hs(X,Y,Z+1),hs(X+1,Y,Z+1),f),L(hs(X,Y+1,Z+1),hs(X+1,Y+1,Z+1),f),g),h);}
enum{TAIL=1,BODY=2,HEAD=4,EYE=8,NOSE=16,SCARF=32,CAP=64,ITEM=128,EGG=256,NEST=512};
static int closedEyes=0;
// One row per age. Lengths are in the cub's units; the ground is always y=-.85.
typedef struct{const char*name;
 V hc;float hs;          // head centre and scale
 V ec;float es,lid,slant;// eye position and size, how far the upper lid is raised, tilt of the lid
 float ms,ear,ruff;      // muzzle size, ear size, length of the cheek fur
 V tc,tr,cc,cr;          // torso and chest ellipsoids
 float neck;             // neck radius (0: the head sits on the shoulders)
 V qc,qr;                // haunch
 V la,lb;float l1,l2;    // foreleg
 float ps,px;            // paw size, half the distance between the front paws
 float ts,tw;            // tail length and thickness
 float yk;               // how much the trunk is stretched above the haunches
 float ny,nz,ns;         // origin and scale of the neck items
 float view,cy;          // canvas width and centre
 float bold,chest;       // stripes, chest fur
}Stage;
static const Stage STG[]={
 {"cub",{0,1.02f,.22f},1,{.3f,.03f,.5f},1,.112f,0,1,1,1,{0,-.08f,-.02f},{.53f,.72f,.46f},{0,.2f,.2f},{.36f,.4f,.3f},0,{.46f,-.48f,.08f},{.29f,.33f,.42f},{.27f,.12f,.24f},{.22f,-.62f,.46f},.17f,.135f,1,.22f,1,.112f,1,0,0,1,3.3f,.55f,0,1},
 {"teen",{0,1.37f,.25f},.82f,{.285f,.045f,.5f},.86f,.10f,.10f,1.14f,1.1f,1.1f,{0,.03f,-.04f},{.42f,.86f,.42f},{0,.4f,.14f},{.32f,.5f,.28f},.27f,{.42f,-.46f,.04f},{.25f,.35f,.42f},{.235f,.38f,.2f},{.2f,-.62f,.44f},.145f,.112f,1.02f,.2f,1.2f,.1f,1.55f,.51f,-.03f,.88f,3.55f,.656f,.45f,1},
 {"adult",{0,1.58f,.32f},.88f,{.275f,.07f,.505f},.72f,.088f,.13f,1.34f,.84f,1.7f,{0,.08f,-.05f},{.62f,.93f,.53f},{0,.46f,.2f},{.53f,.58f,.38f},.43f,{.57f,-.4f,.04f},{.33f,.44f,.48f},{.38f,.4f,.26f},{.28f,-.6f,.48f},.235f,.172f,1.24f,.285f,1.35f,.13f,1.8f,.6f,.05f,1.14f,3.95f,.826f,1,1.2f},
 {"legend",{0,1.69f,.34f},.93f,{.275f,.07f,.505f},.72f,.088f,.15f,1.36f,.82f,2.3f,{0,.11f,-.05f},{.66f,.97f,.55f},{0,.52f,.21f},{.57f,.62f,.40f},.50f,{.6f,-.4f,.04f},{.34f,.45f,.48f},{.40f,.43f,.27f},{.295f,-.6f,.5f},.245f,.178f,1.28f,.3f,1.42f,.14f,1.88f,.65f,.06f,1.22f,4.15f,.91f,1,1.6f},
};
static const Stage*G=STG;
#define HC (G->hc)
I V hsp(V p){return mul(sub(p,HC),1/G->hs);} // world -> head space
I V neckOut(V p){return add(mul(p,G->ns),v(0,G->ny,G->nz));}
static const V M0={0,-.16f,.5f};
I V muzIn(V h){return add(M0,mul(sub(h,M0),1/G->ms));} I V muzOut(V h){return add(M0,mul(sub(h,M0),G->ms));}
I V absx(V p){return v(fabsf(p.x),p.y,p.z);}
static const V TP[6]={{.3f,-.62f,-.3f},{.78f,-.66f,-.22f},{1.08f,-.42f,-.12f},{1.14f,-.05f,-.08f},{1.04f,.24f,-.05f},{1.1f,.46f,-.02f}};
static __thread float tailU;
#define TN 20
static V TQ[TN+1];
static void initTail(void){for(int i=0;i<=TN;i++){float u=i*5.f/TN;int k=(int)fminf(u,4);u-=k;V a=TP[k?k-1:0],b=TP[k],c=TP[k+1],d=TP[k<4?k+2:5];float u2=u*u,u3=u2*u;V q=mul(add(add(mul(a,-u3+2*u2-u),mul(b,3*u3-5*u2+2)),add(mul(c,-3*u3+4*u2+u),mul(d,u3-u2))),.5f);
 float s=G->ts;q=v(.3f+(q.x-.3f)*(1+.35f*(s-1)),-.62f+(q.y+.62f)*s,q.z);TQ[i]=q;}}
I float dTail(V p){float d=9;for(int i=0;i<TN;i++){float t;float e=cap(p,TQ[i],TQ[i+1],G->tw,G->tw,&t);if(e<d){d=e;tailU=(i+t)/TN;}}return d;}
I float dTorso(V p){float d=smin(ell(sub(p,G->tc),G->tr),ell(sub(p,G->cc),G->cr),.2f);
 if(G->neck>0)d=smin(d,cap(p,v(0,G->cc.y+.1f,.02f),v(0,HC.y,HC.z-.16f),G->neck*1.1f,G->neck,0),.22f);return d;}
I float dHaunch(V p){return ell(sub(absx(p),G->qc),G->qr);}
I float dLeg(V p,float*t){return cap(absx(p),G->la,G->lb,G->l1,G->l2,t);}
I float dBody(V p){V q=absx(p);
 float d=smin(dTorso(p),dHaunch(p),.12f);
 d=smin(d,dLeg(p,0),.1f);
 float k=G->ps;V f=v((q.x-G->px)/k,(p.y+.85f)/k-.85f,(p.z-.56f)/k+.56f);
 float w=ell(sub(f,v(0,-.73f,.56f)),v(.175f,.13f,.21f));
 for(int i=0;i<4;i++){float a=(i-1.5f);w=smin(w,ell(sub(f,v(a*.082f,-.755f,.72f-.02f*a*a)),v(.054f,.075f,.085f)),.025f);}
 d=smin(d,w*k,.06f);
 f.x=(q.x-G->px-.34f*(.35f+.65f*k)-(G->qc.x-.46f)*.5f)/k;
 w=ell(sub(f,v(0,-.76f,.45f)),v(.15f,.105f,.25f));
 for(int i=0;i<4;i++){float a=(i-1.5f);w=smin(w,ell(sub(f,v(.02f+a*.066f,-.775f,.66f-.02f*a*a)),v(.045f,.062f,.075f)),.02f);}
 return smin(d,w*k,.05f);}
// upper lid: positive above its edge
I float lidY(V q){float x=(q.x-G->ec.x)/G->es,y=(q.y-G->ec.y)/G->es;return (y-G->lid-G->slant*x+1.3f*(x+.01f)*(x+.01f))*G->es;}
I V earL(V q){V e=sub(q,v(.56f,.53f,-.02f));float k=G->ear;e=v(e.x+(1-k)*.10f,e.y+(1-k)*.16f,e.z);e=mul(e,1/k);float c=cosf(-.55f),s=sinf(-.55f);return v(c*e.x-s*e.y,s*e.x+c*e.y,e.z);}
I float dHead(V p){V h=hsp(p);V q=absx(h),EC=G->ec;float es=G->es;V hm=muzIn(h),qm=absx(hm);
 float d=ell(h,v(.75f,.64f,.62f));
 d=smin(d,ell(sub(q,v(.42f,-.2f,.16f)),v(.33f,.3f,.34f)),.16f);
 d=smin(d,cap(h,v(0,.14f,.5f),muzOut(v(0,-.1f,.67f)),.13f,.09f*G->ms,0),.14f);
 d=smin(d,ell(sub(q,v(EC.x,EC.y+.03f+.14f*es,.46f)),v(.19f,.09f,.12f)),.12f);
 float m=smin(ell(sub(qm,v(.125f,-.24f,.61f)),v(.17f,.135f,.17f)),ell(sub(hm,v(0,-.37f,.52f)),v(.15f,.09f,.15f)),.035f);
 d=smin(d,m*G->ms,.07f);
 float ed=len(sub(q,EC));
 if(closedEyes)d=smin(d,ed-.172f*es,.04f); else d=smax(d,-(len(sub(q,add(EC,v(0,0,.03f))))-.172f*es),.03f);
 if(!closedEyes)d=smin(d,smax(ed-.17f*es-.022f,-lidY(q),.012f),.02f);
 V r=earL(q);
 float ear=ell(r,v(.235f,.27f,.12f));ear=smax(ear,-ell(sub(r,v(0,.0f,.115f)),v(.17f,.205f,.12f)),.03f);
 return smin(d,ear*G->ear,.07f)*G->hs;}
I float earIn(V p){V r=earL(absx(hsp(p)));r.z-=.115f;return ell(r,v(.175f,.21f,.125f));}
I float dEye(V p){return (len(sub(absx(hsp(p)),G->ec))-.17f*G->es)*G->hs;}
I float dNose(V p){V h=muzIn(hsp(p));V q=absx(h);
 float d=smin(ell(sub(q,v(.04f,-.095f,.765f)),v(.062f,.045f,.05f)),ell(sub(h,v(0,-.135f,.765f)),v(.04f,.05f,.045f)),.05f);
 return smax(d,-ell(sub(q,v(.052f,-.115f,.815f)),v(.02f,.013f,.03f)),.015f)*G->ms*G->hs;}
// egg in a straw nest
I float dEgg(V p){V q=sub(p,v(0,.33f,0));float a=.10f,c=cosf(a),s=sinf(a);q=v(c*q.x-s*q.y,s*q.x+c*q.y,q.z);float k=1-.13f*q.y;q.x/=k;q.z/=k;return ell(q,v(.78f,1.0f,.78f))*.8f;}
I float dNest(V p){float r=hypotf(p.x,p.z)-.70f;return ell(v(r,p.y+.64f+.035f*sinf(atan2f(p.x,p.z)*5),0),v(.24f,.19f,1))*.9f;}
// scarf: wrapped tube + second wrap + hanging end, with knit relief
static __thread float su,sv;
I float ring(V p,V c,float rx,float rz,float a,float b,float tilt,float*U,float*W){V q=sub(p,c);q.y-=tilt*q.x+.12f*q.z;float th=atan2f(q.x/rx,q.z/rz);V n=v(sinf(th)*rx,0,cosf(th)*rz);float R=(hypotf(q.x,q.z)-hypotf(n.x,n.z));*U=th;*W=atan2f(q.y/b,R/a);float k=hypotf(R/a,q.y/b);return (k-1)*fminf(a,b)*.9f;}
I float dScarf(V p){p=mul(sub(p,v(0,G->ny,G->nz)),1/G->ns);float u1,w1,u2,w2;
 float a=ring(p,v(0,.40f,.10f),.46f,.42f,.13f,.115f,.05f,&u1,&w1),b=ring(p,v(0,.27f,.12f),.50f,.46f,.12f,.1f,-.09f,&u2,&w2);
 V c=sub(p,v(-.25f,.0f,.62f));float yy=(c.y+.0f);c.x-=.12f*yy;c.z+=.16f*yy*yy+.02f;c.z-=.02f*sinf(c.x*28);
 V q=v(fabsf(c.x)-.135f,fabsf(c.y)-.27f,fabsf(c.z)-.028f);float e=len(v(fmaxf(q.x,0),fmaxf(q.y,0),fmaxf(q.z,0)))+fminf(fmaxf(q.x,fmaxf(q.y,q.z)),0)-.03f;
 float d; if(e<a&&e<b){d=e;su=c.x*9.f;sv=c.y*22;}else if(a<b){d=a;su=w1*3.0f;sv=u1*13;}else{d=b;su=w2*3.0f;sv=u2*13;}
 d=smin(smin(a,b,.02f),e,.025f);
 if(d<.05f){float k=su*2.f,fx=k-floorf(k)-.5f;float br=fabsf(sinf((sv+fabsf(fx)*2.2f)*3.1416f*.5f*1.6f));d-=.017f*br*(1-3.2f*fx*fx)-.004f;}
 return d*.75f*G->ns;}
// cap: dome shell + brim + button
static __thread int capPart;static __thread V capQ;
I V capL(V p){V q=sub(hsp(p),v(-.03f,.42f,.12f));float a=.16f,c=cosf(a),s=sinf(a);q=v(c*q.x-s*q.y,s*q.x+c*q.y,q.z);a=-.16f;c=cosf(a);s=sinf(a);return v(q.x,c*q.y-s*q.z,s*q.y+c*q.z);}
I float dCap(V p){V q=capL(p);capQ=q;
 float d=ell(q,v(.475f,.40f,.485f));d=smax(d,-(q.y+.01f),.02f);
 float az=atan2f(q.x,q.z);float k=az/(6.2832f/6);k=fabsf(k-roundf(k));d+=.010f*expf(-k*k*900)*ss(.02f,.1f,q.y);
 float d2=ell(sub(q,v(0,.4f,0)),v(.05f,.028f,.05f));
 V b=sub(q,v(0,.015f,.42f));float by=b.y+.55f*b.x*b.x+.10f*b.z*b.z*2;float rr=hypotf(b.x/.40f,b.z/.44f);float br=smax((rr-1)*.38f,fabsf(by)-.014f,.02f);
 capPart=0;float m=d;if(br<m){m=br;capPart=1;}if(d2<m){m=d2;capPart=2;}return m*.85f*G->hs;}
static V KL;I V env(V r);
#include "items.h"
static __thread int hitId;
I float map(V p,int mask){float d=9,e;int id=0;
#define T(M,F) if(mask&M){e=F(p);if(e<d){d=e;id=M;}}
 T(TAIL,dTail)T(BODY,dBody)T(HEAD,dHead)T(EYE,dEye)T(NOSE,dNose)
 if(mask&SCARF){V c=sub(p,v(0,G->ny+.2f*G->ns,G->nz+.15f));float bb=len(c)-.85f*G->ns;e=bb>.4f?bb:dScarf(p);if(e<d){d=e;id=SCARF;}}
 if(mask&CAP){V c=sub(hsp(p),v(0,.58f,.28f));float bb=(len(c)-.8f)*G->hs;e=bb>.4f?bb:dCap(p);if(e<d){d=e;id=CAP;}}
 T(ITEM,dItem)T(EGG,dEgg)T(NEST,dNest)
 hitId=id;return d;}
I V grad(V p,int m,float h){float a=map(add(p,v(h,-h,-h)),m),b=map(add(p,v(-h,-h,h)),m),c=map(add(p,v(-h,h,-h)),m),d=map(add(p,v(h,h,h)),m);return nrm(v(a-b-c+d,-a-b+c+d,-a+b-c+d));}
// camera
static int W,H,N;static V CO={0,.55f,7.2f};static float RG=0;static float SC;
I void proj(V p,float*x,float*y,float*z){float d=CO.z-p.z;float s=7.f/d;*x=W*.5f+(p.x-.1f)*s*SC;*y=H*.5f-(p.y-CO.y)*s*SC-(.0f);*z=d;}
I V rayd(float x,float y){return nrm(v((x-W*.5f)/SC/7+.1f/7.f*0,-(y-H*.5f)/SC/7,-1));}
static V KL,FL,RL;
I float shadow(V p,V l,int m,float k){float r=1,t=.03f;for(int i=0;i<22&&t<2.2f;i++){float d=map(add(p,mul(l,t)),m);r=fminf(r,.5f+.5f*k*d/t);if(r<0)break;t+=fmaxf(d,.03f);}r=cl(r);return r*r*(3-2*r);}
I float ao(V p,V n,int m){float o=0,s=1;for(int i=1;i<=5;i++){float h=.045f*i*i*.5f+.01f;o+=(h-map(add(p,mul(n,h)),m))*s;s*=.62f;}return cl(1-1.9f*o);}
static V light(V n,float sh,float a){float k=cl((dot(n,KL)+.35f)/1.35f);k*=sh;float up=.5f+.5f*n.y;float rim=cl(dot(n,RL));
 V r=mul(v(1.0f,.93f,.82f),1.55f*k);r=add(r,mul(mix(v(.52f,.36f,.26f),v(.62f,.72f,.92f),up),.40f*a));r=add(r,mul(v(1,.85f,.7f),.35f*cl(dot(n,FL))*a));return add(r,mul(mix(v(1,.95f,.9f),v(2.6f,1.5f,.35f),RG),.7f*rim*a));}
I V env(V r){float y=r.y;V c=mix(v(.16f,.11f,.08f),v(.5f,.62f,.8f),ss(-.3f,.6f,y));float w=ss(.93f,.965f,dot(r,nrm(v(-.42f,.55f,.75f))));float w2=ss(.972f,.985f,dot(r,nrm(v(.45f,-.1f,.9f))));return add(add(c,mul(v(1,1,1),9*w)),mul(v(1,1,1),1.2f*w2));}
// coat
static V coat(V p,int id,float*L_){float bo=G->bold;V o=mix(v(.74f,.215f,.026f),v(.62f,.145f,.014f),bo),o2=mix(v(.80f,.31f,.06f),v(.72f,.225f,.032f),bo),wh=v(.80f,.735f,.64f),bk=v(.022f,.015f,.013f);
 float n=noise(mul(p,7))-.5f,n2=noise(mul(p,23))-.5f;V c;float Ln=.1f,k=0;
 if(id==NEST){*L_=.26f;return mul(mix(v(.62f,.40f,.15f),v(.40f,.22f,.07f),cl(.5f+1.6f*n2)),.9f);}
 if(id==TAIL){float u=tailU;c=mix(o,o2,.3f+n);k=ss(.15f,.45f,sinf(u*(34+8*bo)+n*1.6f)+.15f*bo);if(u>.9f)k=1;Ln=.075f;*L_=Ln;return mix(c,bk,k);}
 if(id==HEAD){V h=hsp(p),hm=muzIn(h),EC=G->ec;float es=G->es;float x=fabsf(h.x),y=h.y,z=h.z,mx=fabsf(hm.x),my=hm.y,mz=hm.z;n=noise(mul(h,7))-.5f;n2=noise(mul(h,23))-.5f;float side=ss(.45f,.75f,x);c=mix(o,o2,cl(.35f*side+.25f+n*.7f));
  float w=ss(.05f,-.09f,y+.10f+n*.12f-.12f*ss(.1f,.5f,x)+ .12f*ss(.6f,.75f,x))*ss(-.1f,.2f,z);
  w=fmaxf(w,1-ss(.2f,.27f,len(v(mx*1.05f-.13f,my+.27f,(mz-.66f)*.8f))));
  {float ax=(x-EC.x+.01f)/(.17f*(.4f+.6f*es)),ay=(y-EC.y-.05f-.185f*es)/(.075f*(.4f+.6f*es));w=fmaxf(w,.95f*(1-ss(.6f,1.25f,hypotf(ax,ay)+n))*ss(0,.2f,z));}
  w=fmaxf(w,.75f*(1-ss(.18f*es,.18f*es+.07f,len(sub(v(x,y,z),EC))))*ss(.0f,-.14f,y));
  c=mix(c,wh,w);
  Ln=.05f+.075f*ss(.4f,.72f,x)*ss(.35f,-.2f,y)+.03f*ss(.25f,0,z)+.02f*ss(.3f,.5f,y);Ln+=(G->ruff-1)*.085f*ss(.42f,.7f,x)*ss(.3f,-.25f,y);Ln*=1-.55f*(1-ss(.17f,.32f,len(v(mx-.05f,my+.16f,mz-.68f))));
  float ed=len(sub(v(x,y,z),EC))/es;Ln*=.3f+.7f*ss(.17f,.29f,ed);
  // forehead arches
  if(y>.2f&&z>-.25f){float yy=y+.32f*x*x*1.4f-.16f*ss(.05f,.0f,x)*0;float f=yy*30+n*2.0f+ (x<.05f?0:0);float a=ss(.35f-.3f*bo,.7f-.3f*bo,sinf(f))*ss(.36f+.06f*bo,.24f+.06f*bo,x+n2*.08f)*ss(.30f,.36f,y);k=fmaxf(k,a);
   k=fmaxf(k,ss(.035f,.018f,fabsf(x-.0f)+n2*.02f)*ss(.34f,.42f,y));}
  {float f=y*21+x*5+n*2.2f;float a=ss(.4f-.35f*bo,.75f-.35f*bo,sinf(f+1.2f))*ss(.55f-.07f*bo,.66f-.07f*bo,x+n2*.08f)*ss(.42f,.3f,y)*ss(-.48f,-.36f,y);k=fmaxf(k,a);}
  if(!closedEyes){{float ly=lidY(v(x,y,z));k=fmaxf(k,.96f*(1-ss(.178f,.2f,ed))*(ly<0?1:1-ss(.008f,.026f,ly)));}float t=len(v((x-EC.x+.13f*es)*1.2f,(y-EC.y+.10f*es)*.8f,0));k=fmaxf(k,.8f*(1-ss(.02f,.05f,t))*ss(.4f,.5f,z));}
  else {float t=fabsf(y-(EC.y-.075f*es+1.7f/es*(x-EC.x)*(x-EC.x)));k=fmaxf(k,.97f*(1-ss(.014f,.03f,t))*(1-ss(.15f,.175f,fabsf(x-EC.x)/es))*ss(.4f,.5f,z));Ln=fminf(Ln,.03f+.3f*fmaxf(0,ed-.19f));}
  // mouth line
  {float t=fminf(mx<.012f&&my<-.16f&&my>-.31f?0:fmaxf(mx-.012f,0)+(my<-.31f?-.31f-my:my>-.16f?my+.16f:0),fabsf(my-(-.315f-.045f*sinf(cl(mx/.17f)*3.1416f)+.03f*mx/.17f))+fmaxf(0,mx-.17f));k=fmaxf(k,.93f*(1-ss(.008f,.02f,t))*ss(.5f,.6f,mz));}
  // whisker dots
  for(int i=0;i<3;i++)for(int j=0;j<3;j++){float t=hypotf(mx-(.13f+.055f*j),my-(-.19f-.045f*i-.008f*j));k=fmaxf(k,.75f*(1-ss(.006f,.013f,t))*ss(.5f,.6f,mz));}
  float ei=earIn(p);if(y>.3f&&x>.33f){if(ei<.02f){c=mix(v(.80f,.40f,.32f),wh,.15f+.75f*ss(-.45f,-.05f,ei*4+n2*.4f));Ln=.07f+.05f*ss(-.4f,-.8f,ei*3);k=0;}else {float bkk=ss(.02f,.05f,ei)*ss(.36f,.5f,y);c=mix(c,o,1);k=fmaxf(k*(1-bkk),bkk*ss(.68f,.74f,y+n2*.06f));Ln=.05f;}}
  *L_=Ln*G->hs;return mix(c,bk,k);}
 float x=fabsf(p.x),y=p.y,z=p.z,yb=y<-.45f?y:-.45f+(y+.45f)/G->yk,ps=G->ps,dn=(y+.85f)/ps-.85f;c=mix(o,o2,.3f+n*.8f);
 float cw=1+.45f*(G->cr.x/.36f-1),sx=.27f+.10f*(cw-1),in=G->la.x-G->l1*.8f;
 float w=ss(.30f*cw,.18f*cw,x+n*.14f)*ss(-.72f,-.5f,y)*ss(.1f,.2f,z);if(yb<-.0f)w*=ss(in,in-.045f,x);w=fmaxf(w,ss(-.60f,-.70f,dn+n*.08f));c=mix(c,wh,w);
 float leg=ss(.3f,.45f,z)*ss(G->la.x+.15f+.1f*bo,G->la.x+.10f+.1f*bo,x)*ss(.05f,-.1f,yb);
 float a=ss(.35f-.25f*bo,.7f-.25f*bo,sinf(y*23+x*6+n*2.6f))*ss(sx,sx+.15f,x+n2*.1f)*ss(-.72f,-.6f,dn);
 float b=ss(.55f-.3f*bo,.85f-.3f*bo,sinf(y*27+n*2.4f))*ss(in+.03f,in+.13f,x+n2*.06f)*ss(-.6f,-.5f,dn);
 k=a*(1-leg)+b*leg;
 Ln=.095f+.06f*G->chest*ss(.3f*cw,.1f*cw,x)*ss(-.1f,.2f,yb)*ss(0,.2f,z);if(G->chest>1.5f)Ln+=.07f*ss(.1f,.4f,yb);Ln*=1-.62f*ss(-.45f,-.66f,dn);Ln*=1-.35f*leg;
 // toe gaps
 if(dn<-.68f){float zf=(z-.56f)/ps+.56f,hx=G->px+.34f*(.35f+.65f*ps)+(G->qc.x-.46f)*.5f+.02f*ps,mid=(G->px+hx)*.5f+.02f;float tx=z>.5f&&x<mid?(x-G->px)/(.082f*ps):(x-hx)/(.066f*ps);float g=fabsf(tx-roundf(tx));if(fabsf(tx)<1.4f&&zf>.6f)k=fmaxf(k,.75f*(1-ss(.05f,.13f,g))*ss(-.68f,-.71f,dn));Ln*=.7f;}
 *L_=Ln;return mix(c,bk,k);}
static V eyeShade(V p,V n,V vd){V h=hsp(p);V EC=G->ec;float sx=h.x<0?-1:1;V q=mul(sub(h,v(sx*EC.x,EC.y,EC.z)),1/G->es);V ax=nrm(v(-sx*.03f,.02f,1));float c=dot(nrm(q),ax);float r=acosf(cl(c))/.98f;
 V u=sub(q,mul(ax,dot(q,ax)));float th=atan2f(u.y,u.x);float st=noise(v(cosf(th)*9+5*sx,sinf(th)*9,r*3))*.6f+noise(v(cosf(th)*24,sinf(th)*24,r*2))*.5f;
 V ir=mix(v(.95f,.55f,.08f),v(.36f,.17f,.02f),ss(.55f,1.f,r));ir=mul(ir,.55f+.8f*st);ir=mul(ir,1+1.0f*ss(.2f,-.8f,u.y/.17f)); // lower glow
 V col=mix(v(.004f,.004f,.005f),ir,ss(.60f,.67f,r));col=mix(col,v(.02f,.012f,.008f),ss(.86f,.98f,r));
 float lid=ss(.17f,.03f,u.y)*.75f+.25f;col=mul(col,1.5f*lid);
 V R=sub(vd,mul(n,2*dot(vd,n)));float F=.045f+.5f*powf(1-cl(-dot(vd,n)),5);return add(col,mul(env(R),F*2.2f));}
static float *C,*Z,*A;
static int RECEIVE;
static void put(int x,int y,float z,V c,float a){if(x<0||y<0||x>=W||y>=H)return;long i=(long)y*W+x;if(z<Z[i]){Z[i]=z;C[i*3]=c.x;C[i*3+1]=c.y;C[i*3+2]=c.z;A[i]=a;}}
static unsigned rs;I float rnd(void){rs^=rs<<13;rs^=rs>>17;rs^=rs<<5;return (rs&0xffffff)/16777216.f;}
static void line(V a,V b,float w0,float w1,V c0,V c1){float x0,y0,z0,x1,y1,z1;proj(a,&x0,&y0,&z0);proj(b,&x1,&y1,&z1);float L=fmaxf(fabsf(x1-x0),fabsf(y1-y0));int n=(int)L+1;for(int i=0;i<=n;i++){float t=(float)i/n;float x=x0+(x1-x0)*t,y=y0+(y1-y0)*t,z=z0+(z1-z0)*t,w=w0+(w1-w0)*t;V c=mix(c0,c1,t);int r=(int)ceilf(w*.5f);if(w<=1.2f){put(x,y,z,c,1);continue;}for(int j=-r;j<=r;j++)for(int k=-r;k<=r;k++)if(j*j+k*k<=w*w*.25f)put(x+k,y+j,z,c,1);}}
typedef struct{V p[7];V c[7];float w;int n;}S;
static void fur(int id,int count,int occ,V lo,V hi,float dens){S*s=malloc(sizeof(S)*(long)count);
#pragma omp parallel for schedule(dynamic,4096)
 for(int i=0;i<count;i++){unsigned r=(i+1)*2654435761u^(id*97531u);if(!r)r=1;
#define R ({r^=r<<13;r^=r>>17;r^=r<<5;(r&0xffffff)/16777216.f;})
  s[i].n=0;R;R;V p=v(lo.x+(hi.x-lo.x)*R,lo.y+(hi.y-lo.y)*R,lo.z+(hi.z-lo.z)*R);float d=0;int ok=1;
  for(int k=0;k<9;k++){d=map(p,id);if(k==0&&fabsf(d)>.3f){ok=0;break;}p=sub(p,mul(grad(p,id,.002f),d*.9f));}
  if(!ok||fabsf(map(p,id))>.004f)continue;V n=grad(p,id,.006f);if(n.z<-.35f)continue;
  if(id==NEST&&dEgg(p)<.01f)continue;
  if(id==HEAD){if(!closedEyes&&dEye(p)<.012f)continue;if(dNose(p)<.006f)continue;}
  dTail(p);float Ln;V c=coat(p,id,&Ln);V g;
  if(id==HEAD){V h=hsp(p);g=sub(h,v(0,-.08f,.72f));g.y-=.25f*ss(.3f,.7f,fabsf(h.x));g=nrm(g);if(earIn(p)<.02f&&h.y>.3f&&fabsf(h.x)>.33f)g=nrm(v(h.x>0?-.5f:.5f,.55f,.7f));else if(h.y>.55f&&fabsf(h.x)>.4f)g=nrm(v(h.x*.5f,1,0));}
  else if(id==TAIL){int k=(int)fminf(tailU*TN,TN-1);g=nrm(sub(TQ[k+1],TQ[k]));}
  else if(id==NEST){g=nrm(v(-p.z,.25f*(R-.5f),p.x));if(R<.5f)g=mul(g,-1);g=add(g,mul(v(R-.5f,R-.5f,R-.5f),1.3f));}
  else g=nrm(v(p.x*.35f,-1,.12f));
  V ncl=v(noise(mul(p,16))-.5f,noise(mul(add(p,v(9,3,1)),16))-.5f,noise(mul(add(p,v(2,7,5)),16))-.5f);
  V nc2=v(noise(mul(p,48))-.5f,noise(mul(add(p,v(4,3,8)),48))-.5f,noise(mul(add(p,v(5,1,6)),48))-.5f);
  g=nrm(add(add(g,mul(ncl,.9f)),mul(nc2,.75f)));g=add(g,mul(v(R-.5f,R-.5f,R-.5f),.55f));
  g=nrm(sub(g,mul(n,dot(g,n))));
  float a=fmaxf(ao(p,n,occ),id==BODY?.3f:0),sh=shadow(add(p,mul(n,.03f)),KL,occ,5);if(id==BODY)sh=.12f+.88f*sh;float l=Ln*(.65f+.6f*R)*(1+.5f*(noise(mul(p,30))-.5f));float vv=.58f+.8f*R*R+.25f*(noise(mul(p,55)));
  float lift=.42f;V q=p;s[i].w=dens*(.8f+.6f*R)*(id==NEST?4.2f:1);s[i].n=7;
  for(int k=0;k<7;k++){float t=k/6.f;V dir=nrm(add(mul(n,lift*(1-.75f*t)+.06f),mul(g,.75f+.25f*t)));dir.y-=.12f*t;s[i].p[k]=q;
   V nn=nrm(add(n,mul(g,.0f)));V li=light(nn,sh,a);float tl=dot(dir,KL),tv=dir.z;float sp=powf(cl(sqrtf(cl(1-tl*tl))*sqrtf(cl(1-tv*tv))-tl*-tv*0+tl*tv),24);
   float root=.10f+.98f*ss(.05f,.85f,t);V cc=mul(c,vv);cc=mix(cc,mul(add(cc,mul(v(.05f,.04f,.03f),cl(c.x*2.5f))),1.25f),t*t);V o=had(cc,mul(li,root));o=add(o,mul(v(1,.93f,.82f),.10f*sp*sh*t));s[i].c[k]=o;q=add(q,mul(dir,l/6));}
 }
 for(int i=0;i<count;i++)for(int k=0;k+1<s[i].n;k++){float t0=k/6.f,t1=(k+1)/6.f;line(s[i].p[k],s[i].p[k+1],s[i].w*(1-.75f*t0),s[i].w*(1-.75f*t1),s[i].c[k],s[i].c[k+1]);}
 free(s);}
static void surf(int show,int hold,int occ){int m=show|hold;
#pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){V d=v((x+.5f-W*.5f)/SC/7.f,-(y+.5f-H*.5f)/SC/7.f,-1);V o=v(.1f,CO.y,CO.z);d=nrm(d);o.x=.1f+0;float t=5.4f;/* orth offset matches proj */
  int hit=0;for(int i=0;i<110&&t<9.2f;i++){float e=map(add(o,mul(d,t)),m);if(e<.0012f){hit=1;break;}t+=e*.85f;}
  if(!hit)continue;V p=add(o,mul(d,t));map(p,m);int id=hitId;float z=CO.z-p.z;V n=grad(p,m,.0025f);
  if(id&hold){ // shadow catcher: how much the shown item darkens what is under it
   float k=0;if(RECEIVE){float a0=ao(p,n,hold),a1=ao(p,n,m);float sd=map(p,show);if(sd>.45f)a1=a0;float s1=shadow(add(p,mul(n,.03f)),KL,show,5);k=cl((a0-a1)/(a0+.15f))*.6f+ .26f*(1-s1)*ss(.75f,.3f,sd)*cl(dot(n,KL)+.2f);}
   put(x,y,z,v(0,0,0),cl(k)*.85f);continue;}
  float a=ao(p,n,occ),sh=shadow(add(p,mul(n,.02f)),KL,occ,7);V li=light(n,sh,a),c;V hv=nrm(sub(KL,d));float nh=cl(dot(n,hv));
  if(id==EYE){c=eyeShade(p,n,d);c=mul(c,.5f+.5f*a);}
  else if(id==NOSE){float b=noise(mul(p,130));c=had(v(.62f,.20f,.17f),li);c=mul(c,.8f+.3f*b);c=add(c,mul(v(1,1,1),(.55f*powf(nh,60)+.12f*powf(nh,10))*sh));}
  else if(id==SCARF){dScarf(p);float f=floorf(sv/7.f);V col=((int)f&1)?v(.86f,.80f,.68f):v(.62f,.035f,.05f);col=mul(col,.8f+.4f*noise(mul(p,90)));c=had(col,li);c=mul(c,.55f+.45f*a);}
  else if(id==CAP){dCap(p);V q=capQ;V col=v(.045f,.16f,.50f);if(capPart==1)col=q.z>0&&n.y<-.2f?v(.03f,.1f,.32f):v(.70f,.045f,.05f);if(capPart==2)col=v(.70f,.045f,.05f);
   float az=atan2f(q.x,q.z);float kk=az/(6.2832f/6);kk=fabsf(kk-roundf(kk));float wv=.86f+.14f*sinf((q.x+q.y)*420)*sinf((q.x-q.y)*420);
   if(!capPart){float st=(1-ss(.004f,.009f,fabsf(kk-.045f)))*ss(-.2f,.2f,sinf(q.y*150));col=mix(col,v(.5f,.62f,.85f),.7f*st);
    if(q.z>.2f){ // embroidered leaf-sprout badge
      float bx=q.x,by=q.y-.17f;float R0=hypotf(bx,by);if(R0<.115f)col=v(.88f,.86f,.8f);if(R0>.103f&&R0<.115f)col=v(.70f,.045f,.05f);
      float lx=fabsf(bx),e1=hypotf((lx*.8f+(by-.02f)*-.6f-.012f)/.05f,(lx*.6f+(by-.02f)*.8f-.0f-.0f)/.024f);float px=lx-.036f,py=by-.022f;float cc=.82f,s2=.57f;e1=hypotf((cc*px+s2*py)/.042f,(-s2*px+cc*py)/.021f);if(e1<1||(lx<.007f&&by<.012f&&by>-.065f))col=mul(v(.06f,.40f,.09f),.85f+.3f*sinf((px+py)*500));}}
   else if(capPart==1){float rr=hypotf(q.x/.40f,(q.z-.42f)/.44f);for(int j=0;j<4;j++){float t0=.92f-.09f*j;if(fabsf(rr-t0)<.007f&&sinf(atan2f(q.x,q.z-.3f)*110)>-.3f)col=mix(col,v(.95f,.6f,.55f),.55f);}}
   c=had(mul(col,wv),li);c=add(c,mul(v(1,1,1),.035f*powf(nh,12)*sh));}
  else if(id==ITEM){dItem(p);c=itemShade(p,n,d,li,a,sh);}
  else if(id==EGG)c=eggShade(p,n,d,li,a,sh);
  else{float Ln;dTail(p);c=had(coat(p,id,&Ln),li);c=mul(c,id==HEAD&&(!closedEyes&&dEye(p)<.03f)?.3f:.42f);
   if(id==HEAD&&earIn(p)<.02f)c=had(v(.75f,.36f,.30f),mul(li,.6f));}
  put(x,y,z,c,id==ITEM?itemAlpha:1);}}
static void whiskers(void){rs=777;for(int s=-1;s<=1;s+=2)for(int i=0;i<3;i++)for(int j=0;j<3;j++){V p=add(HC,mul(muzOut(v(s*(.13f+.055f*j),-.19f-.045f*i-.008f*j,.74f-.05f*j)),G->hs));V d=nrm(v(s*1.f,.22f-.2f*i+.08f*(rnd()-.5f),.25f));float L=(.5f+.12f*rnd()-.06f*i)*(.35f+.65f*G->hs);for(int k=0;k<24;k++){float t=k/24.f;V q=add(p,mul(d,L/24));d.y-=.012f;d.z-=.02f;V c=mul(v(1.2f,1.15f,1.08f),1);line(p,q,N*1.25f*(1-t)+.8f,N*1.25f*(1-t-.04f)+.8f,c,c);p=q;}}}
static void fuzz(int occ){int n=60000;for(int i=0;i<n;i++){rs=(i+3)*2654435761u;if(!rs)rs=1;rnd();rnd();V p=neckOut(v(-.75f+1.5f*rnd(),-.35f+.95f*rnd(),-.2f+1.0f*rnd()));int ok=1;for(int k=0;k<7;k++){float d=map(p,SCARF);if(k==0&&d>.1f){ok=0;break;}p=sub(p,mul(grad(p,SCARF,.003f),d));}if(!ok||fabsf(map(p,SCARF))>.004f)continue;V g=grad(p,SCARF,.004f);if(g.z<-.3f)continue;if(map(p,occ&~SCARF)<0)continue;dScarf(p);V col=((int)floorf(sv/7.f)&1)?v(.86f,.80f,.68f):v(.62f,.035f,.05f);V c=mul(had(col,light(g,shadow(add(p,mul(g,.02f)),KL,occ,6),ao(p,g,occ))),1.05f);V d=nrm(add(g,mul(v(rnd()-.5f,rnd()-.5f,rnd()-.5f),2.4f)));line(p,add(p,mul(d,.012f+.022f*rnd())),1,1,c,c);}
 // fringe
 for(int i=0;i<900;i++){rs=(i+11)*2654435761u;rnd();rnd();int b=i%9;float x0=-.125f+.031f*b+.018f*(rnd()-.5f);float yy=-.28f;V p=v(-.25f+x0+.12f*yy,yy,.60f-.16f*yy*yy+.03f*(rnd()-.5f));V d=v(.12f*(rnd()-.5f)*.6f,-1,-.12f);V c0=mul((b&1)?v(.86f,.80f,.68f):v(.62f,.035f,.05f),.6f+1.0f*rnd());for(int k=0;k<8;k++){V q=add(p,mul(d,.016f));d.x+=.12f*(rnd()-.5f);line(neckOut(p),neckOut(q),1.6f,1.6f,c0,c0);p=q;}}}
static void save(const char*f){int w=W/N,h=H/N;unsigned char*o=calloc((long)w*h,4);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){float r[3]={0,0,0},a=0;for(int j=0;j<N;j++)for(int i=0;i<N;i++){long k=(long)(y*N+j)*W+x*N+i;float al=A[k];a+=al;for(int c=0;c<3;c++){float q=C[k*3+c]*.92f;q=(q*(2.51f*q+.03f))/(q*(2.43f*q+.59f)+.14f);q=cl(q);q=q<=.0031308f?12.92f*q:1.055f*powf(q,1/2.4f)-.055f;r[c]+=q*al;}}
  unsigned char*p=o+4*((long)y*w+x);for(int c=0;c<3;c++)p[c]=a>0?cl(r[c]/a)*255+.5f:0;p[3]=a/(N*N)*255+.5f;}
 FILE*F=fopen(f,"wb");fprintf(F,"P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n",w,h);fwrite(o,4,(long)w*h,F);fclose(F);free(o);}
static void clr(void){for(long i=0;i<(long)W*H;i++){Z[i]=1e9;A[i]=0;C[i*3]=C[i*3+1]=C[i*3+2]=0;}}
// short curls on the jacket's collar
static void fleece(void){for(int i=0;i<160000;i++){rs=(i+5)*2654435761u;rnd();rnd();V p=neckOut(v(-.7f+1.4f*rnd(),.1f+.5f*rnd(),-.4f+1.1f*rnd()));int ok=1;for(int k=0;k<7;k++){float d=map(p,ITEM);if(k==0&&d>.12f){ok=0;break;}p=sub(p,mul(grad(p,ITEM,.003f),d));}
  if(!ok||fabsf(map(p,ITEM))>.004f||iP!=6)continue;V g=grad(p,ITEM,.008f);if(g.z<-.3f||map(p,BODY|HEAD)<0)continue;V c=mul(had(v(.92f,.85f,.72f),light(g,shadow(add(p,mul(g,.02f)),KL,ITEM|BODY|HEAD,6),ao(p,g,ITEM|BODY|HEAD))),.75f+.5f*rnd());
  V d=nrm(add(g,mul(v(rnd()-.5f,rnd()-.5f,rnd()-.5f),1.8f)));for(int k=0;k<4;k++){V q=add(p,mul(d,.010f));d=nrm(add(d,mul(v(rnd()-.5f,rnd()-.5f,rnd()-.5f),1.6f)));line(p,q,1.6f,1.4f,c,c);p=q;}}}
// usage: pet SIZE SUPERSAMPLING STAGE LAYER[,LAYER...]   -> STAGE-LAYER.pam
static void furBox(int id,float n,int occ,V lo,V hi,float wd){V e=sub(hi,lo);float k=3.3f/G->view;fur(id,(int)(n*e.x*e.y*e.z*k*k),occ,lo,hi,wd);}
int main(int c,char**a){if(c<5){fprintf(stderr,"usage: pet size supersampling stage layers\n");return 1;}
 int s=atoi(a[1]);N=atoi(a[2]);int egg=!strcmp(a[3],"egg");for(int i=0;i<(int)(sizeof STG/sizeof*STG);i++)if(!strcmp(a[3],STG[i].name))G=STG+i;
 W=H=s*N;CO.y=G->cy;SC=W/G->view;RG=!strcmp(a[3],"legend");initTail();KL=nrm(v(-.55f,.75f,.65f));FL=nrm(v(.8f,.1f,.6f));RL=nrm(v(.55f,.45f,-.75f));
 C=malloc(12L*W*H);Z=malloc(4L*W*H);A=malloc(4L*W*H);float wd=2.6f*W/2400.f*(.5f+.5f*3.3f/G->view);int hd=HEAD|EYE|NOSE;
 float hs=G->hs;V hl=add(HC,v(-1*hs,-.72f*hs,-.72f*hs)),hh=add(HC,v(hs,.98f*hs,.92f*hs));
 float bx=G->qc.x+G->qr.x+.12f;V bl=v(-bx,-.95f,-.6f),bh=v(bx,G->cc.y+G->cr.y+.25f,1.0f);
 for(char*l=strtok(a[4],",");l;l=strtok(0,",")){clr();RECEIVE=0;closedEyes=0;
  if(egg){CO.y=.36f;surf(EGG,0,EGG|NEST);surf(NEST,EGG,EGG|NEST);fur(NEST,420000,EGG|NEST,v(-1.15f,-.95f,-1.1f),v(1.15f,-.2f,1.1f),wd);}
  else if(!strcmp(l,"tail")){surf(TAIL,0,TAIL|BODY);furBox(TAIL,1190000,TAIL|BODY,v(.15f,-.85f,-.5f),v(1.5f,-.62f+1.35f*G->ts,.2f),wd);}
  else if(!strcmp(l,"body")){surf(BODY,0,BODY|hd);furBox(BODY,620000,BODY|HEAD,bl,bh,wd);}
  else if(!strcmp(l,"head")){surf(hd,0,hd);furBox(HEAD,770000/(hs*hs),hd,hl,hh,wd);whiskers();}
  else if(!strcmp(l,"blink")){closedEyes=1;surf(HEAD|NOSE,0,HEAD|NOSE);furBox(HEAD,770000/(hs*hs),HEAD|NOSE,hl,hh,wd);whiskers();}
  else if(!strcmp(l,"scarf")){RECEIVE=1;surf(SCARF,BODY,SCARF|BODY|HEAD);fuzz(SCARF|BODY|HEAD);}
  else if(!strcmp(l,"cap")){RECEIVE=1;surf(CAP,HEAD,CAP|HEAD);}
  else{int k=itemInit(l);if(k<0){fprintf(stderr,"unknown layer %s\n",l);return 1;}RECEIVE=1;int on=k<HEAD_ITEMS?HEAD|(k==GLASSES?NOSE:0):BODY;surf(ITEM,on,ITEM|on|(on==BODY?HEAD:0));if(k==JACKET)fleece();}
  char f[99];snprintf(f,99,"%s-%s.pam",a[3],l);save(f);}
 return 0;}
