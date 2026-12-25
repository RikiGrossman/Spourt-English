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
enum{TAIL=1,BODY=2,HEAD=4,EYE=8,NOSE=16,SCARF=32,CAP=64};
static int closedEyes=0;
static const V HC={0,1.02f,.22f};
static const V TP[6]={{.3f,-.62f,-.3f},{.78f,-.66f,-.22f},{1.08f,-.42f,-.12f},{1.14f,-.05f,-.08f},{1.04f,.24f,-.05f},{1.1f,.46f,-.02f}};
static __thread float tailU;
#define TN 20
static V TQ[TN+1];
static void initTail(void){for(int i=0;i<=TN;i++){float u=i*5.f/TN;int k=(int)fminf(u,4);u-=k;V a=TP[k?k-1:0],b=TP[k],c=TP[k+1],d=TP[k<4?k+2:5];float u2=u*u,u3=u2*u;TQ[i]=mul(add(add(mul(a,-u3+2*u2-u),mul(b,3*u3-5*u2+2)),add(mul(c,-3*u3+4*u2+u),mul(d,u3-u2))),.5f);}}
I float dTail(V p){float d=9;for(int i=0;i<TN;i++){float t;float e=cap(p,TQ[i],TQ[i+1],.112f,.112f,&t);if(e<d){d=e;tailU=(i+t)/TN;}}return d;}
I float dBody(V p){V q=p;q.x=fabsf(p.x);
 float d=ell(sub(p,v(0,-.08f,-.02f)),v(.53f,.72f,.46f));
 d=smin(d,ell(sub(p,v(0,.2f,.2f)),v(.36f,.4f,.3f)),.2f);
 d=smin(d,ell(sub(q,v(.46f,-.48f,.08f)),v(.29f,.33f,.42f)),.12f);
 d=smin(d,cap(q,v(.27f,.12f,.24f),v(.22f,-.62f,.46f),.17f,.135f,0),.1f);
 float w=ell(sub(q,v(.22f,-.73f,.56f)),v(.175f,.13f,.21f));
 for(int i=0;i<4;i++){float a=(i-1.5f);w=smin(w,ell(sub(q,v(.22f+a*.082f,-.755f,.72f-.02f*a*a)),v(.054f,.075f,.085f)),.025f);}
 d=smin(d,w,.06f);
 w=ell(sub(q,v(.56f,-.76f,.45f)),v(.15f,.105f,.25f));
 for(int i=0;i<4;i++){float a=(i-1.5f);w=smin(w,ell(sub(q,v(.58f+a*.066f,-.775f,.66f-.02f*a*a)),v(.045f,.062f,.075f)),.02f);}
 return smin(d,w,.05f);}
static const V EC={.3f,.03f,.5f};
I float lidY(V q){float x=q.x-EC.x;return q.y-EC.y-.112f+1.3f*(x+.01f)*(x+.01f);}
I float dHead(V p){V h=sub(p,HC);V q=v(fabsf(h.x),h.y,h.z);
 float d=ell(h,v(.75f,.64f,.62f));
 d=smin(d,ell(sub(q,v(.42f,-.2f,.16f)),v(.33f,.3f,.34f)),.16f);
 d=smin(d,cap(h,v(0,.14f,.5f),v(0,-.1f,.67f),.13f,.09f,0),.14f);
 d=smin(d,ell(sub(q,v(.3f,.2f,.46f)),v(.19f,.09f,.12f)),.12f);
 float m=smin(ell(sub(q,v(.125f,-.24f,.61f)),v(.17f,.135f,.17f)),ell(sub(h,v(0,-.37f,.52f)),v(.15f,.09f,.15f)),.035f);
 d=smin(d,m,.07f);
 if(closedEyes)d=smin(d,len(sub(q,EC))-.172f,.04f); else d=smax(d,-(len(sub(q,add(EC,v(0,0,.03f))))-.172f),.03f);
 if(!closedEyes)d=smin(d,smax(len(sub(q,EC))-.192f,-lidY(q),.012f),.02f);
 V e=sub(q,v(.56f,.53f,-.02f));float c=cosf(-.55f),s=sinf(-.55f);V r=v(c*e.x-s*e.y,s*e.x+c*e.y,e.z);
 float ear=ell(r,v(.235f,.27f,.12f));ear=smax(ear,-ell(sub(r,v(0,.0f,.115f)),v(.17f,.205f,.12f)),.03f);
 return smin(d,ear,.07f);}
I float earIn(V p){V h=sub(p,HC);V e=sub(v(fabsf(h.x),h.y,h.z),v(.56f,.53f,-.02f));float c=cosf(-.55f),s=sinf(-.55f);V r=v(c*e.x-s*e.y,s*e.x+c*e.y,e.z-.115f);return ell(r,v(.175f,.21f,.125f));}
I float dEye(V p){V h=sub(p,HC);V q=v(fabsf(h.x),h.y,h.z);return len(sub(q,EC))-.17f;}
I float dNose(V p){V h=sub(p,HC);V q=v(fabsf(h.x),h.y,h.z);
 float d=smin(ell(sub(q,v(.04f,-.095f,.765f)),v(.062f,.045f,.05f)),ell(sub(h,v(0,-.135f,.765f)),v(.04f,.05f,.045f)),.05f);
 return smax(d,-ell(sub(q,v(.052f,-.115f,.815f)),v(.02f,.013f,.03f)),.015f);}
// scarf: wrapped tube + second wrap + hanging end, with knit relief
static __thread float su,sv;
I float ring(V p,V c,float rx,float rz,float a,float b,float tilt,float*U,float*W){V q=sub(p,c);q.y-=tilt*q.x+.12f*q.z;float th=atan2f(q.x/rx,q.z/rz);V n=v(sinf(th)*rx,0,cosf(th)*rz);float R=(hypotf(q.x,q.z)-hypotf(n.x,n.z));*U=th;*W=atan2f(q.y/b,R/a);float k=hypotf(R/a,q.y/b);return (k-1)*fminf(a,b)*.9f;}
I float dScarf(V p){float u1,w1,u2,w2;
 float a=ring(p,v(0,.40f,.10f),.46f,.42f,.13f,.115f,.05f,&u1,&w1),b=ring(p,v(0,.27f,.12f),.50f,.46f,.12f,.1f,-.09f,&u2,&w2);
 V c=sub(p,v(-.25f,.0f,.62f));float yy=(c.y+.0f);c.x-=.12f*yy;c.z+=.16f*yy*yy+.02f;c.z-=.02f*sinf(c.x*28);
 V q=v(fabsf(c.x)-.135f,fabsf(c.y)-.27f,fabsf(c.z)-.028f);float e=len(v(fmaxf(q.x,0),fmaxf(q.y,0),fmaxf(q.z,0)))+fminf(fmaxf(q.x,fmaxf(q.y,q.z)),0)-.03f;
 float d; if(e<a&&e<b){d=e;su=c.x*9.f;sv=c.y*22;}else if(a<b){d=a;su=w1*3.0f;sv=u1*13;}else{d=b;su=w2*3.0f;sv=u2*13;}
 d=smin(smin(a,b,.02f),e,.025f);
 if(d<.05f){float k=su*2.f,fx=k-floorf(k)-.5f;float br=fabsf(sinf((sv+fabsf(fx)*2.2f)*3.1416f*.5f*1.6f));d-=.017f*br*(1-3.2f*fx*fx)-.004f;}
 return d*.75f;}
// cap: dome shell + brim + button
static __thread int capPart;static __thread V capQ;
I V capL(V p){V q=sub(sub(p,HC),v(-.03f,.42f,.12f));float a=.16f,c=cosf(a),s=sinf(a);q=v(c*q.x-s*q.y,s*q.x+c*q.y,q.z);a=-.16f;c=cosf(a);s=sinf(a);return v(q.x,c*q.y-s*q.z,s*q.y+c*q.z);}
I float dCap(V p){V q=capL(p);capQ=q;
 float d=ell(q,v(.475f,.40f,.485f));d=smax(d,-(q.y+.01f),.02f);
 float az=atan2f(q.x,q.z);float k=az/(6.2832f/6);k=fabsf(k-roundf(k));d+=.010f*expf(-k*k*900)*ss(.02f,.1f,q.y);
 float d2=ell(sub(q,v(0,.4f,0)),v(.05f,.028f,.05f));
 V b=sub(q,v(0,.015f,.42f));float by=b.y+.55f*b.x*b.x+.10f*b.z*b.z*2;float rr=hypotf(b.x/.40f,b.z/.44f);float br=smax((rr-1)*.38f,fabsf(by)-.014f,.02f);
 capPart=0;float m=d;if(br<m){m=br;capPart=1;}if(d2<m){m=d2;capPart=2;}return m*.85f;}
static __thread int hitId;
I float map(V p,int mask){float d=9,e;int id=0;
#define T(M,F) if(mask&M){e=F(p);if(e<d){d=e;id=M;}}
 T(TAIL,dTail)T(BODY,dBody)T(HEAD,dHead)T(EYE,dEye)T(NOSE,dNose)
 if(mask&SCARF){V c=sub(p,v(0,.2f,.15f));float bb=len(c)-.85f;e=bb>.4f?bb:dScarf(p);if(e<d){d=e;id=SCARF;}}
 if(mask&CAP){V c=sub(p,v(0,1.6f,.5f));float bb=len(c)-.8f;e=bb>.4f?bb:dCap(p);if(e<d){d=e;id=CAP;}}
 hitId=id;return d;}
I V grad(V p,int m,float h){float a=map(add(p,v(h,-h,-h)),m),b=map(add(p,v(-h,-h,h)),m),c=map(add(p,v(-h,h,-h)),m),d=map(add(p,v(h,h,h)),m);return nrm(v(a-b-c+d,-a-b+c+d,-a+b-c+d));}
// camera
static int W,H,N;static V CO={0,.55f,7.2f};static float SC;
I void proj(V p,float*x,float*y,float*z){float d=CO.z-p.z;float s=7.f/d;*x=W*.5f+(p.x-.1f)*s*SC;*y=H*.5f-(p.y-CO.y)*s*SC-(.0f);*z=d;}
I V rayd(float x,float y){return nrm(v((x-W*.5f)/SC/7+.1f/7.f*0,-(y-H*.5f)/SC/7,-1));}
static V KL,FL,RL;
I float shadow(V p,V l,int m,float k){float r=1,t=.03f;for(int i=0;i<22&&t<2.2f;i++){float d=map(add(p,mul(l,t)),m);r=fminf(r,.5f+.5f*k*d/t);if(r<0)break;t+=fmaxf(d,.03f);}r=cl(r);return r*r*(3-2*r);}
I float ao(V p,V n,int m){float o=0,s=1;for(int i=1;i<=5;i++){float h=.045f*i*i*.5f+.01f;o+=(h-map(add(p,mul(n,h)),m))*s;s*=.62f;}return cl(1-1.9f*o);}
static V light(V n,float sh,float a){float k=cl((dot(n,KL)+.35f)/1.35f);k*=sh;float up=.5f+.5f*n.y;float rim=cl(dot(n,RL));
 V r=mul(v(1.0f,.93f,.82f),1.55f*k);r=add(r,mul(mix(v(.52f,.36f,.26f),v(.62f,.72f,.92f),up),.40f*a));r=add(r,mul(v(1,.85f,.7f),.35f*cl(dot(n,FL))*a));return add(r,mul(v(1,.95f,.9f),.7f*rim*a));}
I V env(V r){float y=r.y;V c=mix(v(.16f,.11f,.08f),v(.5f,.62f,.8f),ss(-.3f,.6f,y));float w=ss(.93f,.965f,dot(r,nrm(v(-.42f,.55f,.75f))));float w2=ss(.972f,.985f,dot(r,nrm(v(.45f,-.1f,.9f))));return add(add(c,mul(v(1,1,1),9*w)),mul(v(1,1,1),1.2f*w2));}
// coat
static V coat(V p,int id,float*L_){V o=v(.74f,.215f,.026f),o2=v(.80f,.31f,.06f),wh=v(.80f,.735f,.64f),bk=v(.022f,.015f,.013f);
 float n=noise(mul(p,7))-.5f,n2=noise(mul(p,23))-.5f;V c;float Ln=.1f,k=0;
 if(id==TAIL){float u=tailU;c=mix(o,o2,.3f+n);k=ss(.15f,.45f,sinf(u*34+n*1.6f));if(u>.9f)k=1;Ln=.075f;*L_=Ln;return mix(c,bk,k);}
 if(id==HEAD){V h=sub(p,HC);float x=fabsf(h.x),y=h.y,z=h.z;float side=ss(.45f,.75f,x);c=mix(o,o2,cl(.35f*side+.25f+n*.7f));
  float w=ss(.05f,-.09f,y+.10f+n*.12f-.12f*ss(.1f,.5f,x)+ .12f*ss(.6f,.75f,x))*ss(-.1f,.2f,z);
  w=fmaxf(w,1-ss(.2f,.27f,len(v(x*1.05f-.13f,y+.27f,(z-.66f)*.8f))));
  {float ax=(x-.29f)/.17f,ay=(y-.265f)/.075f;w=fmaxf(w,.95f*(1-ss(.6f,1.25f,hypotf(ax,ay)+n))*ss(0,.2f,z));}
  w=fmaxf(w,.75f*(1-ss(.18f,.25f,len(sub(v(x,y,z),EC))))*ss(.0f,-.14f,y));
  c=mix(c,wh,w);
  Ln=.05f+.075f*ss(.4f,.72f,x)*ss(.35f,-.2f,y)+.03f*ss(.25f,0,z)+.02f*ss(.3f,.5f,y);Ln*=1-.55f*(1-ss(.17f,.32f,len(v(x-.05f,y+.16f,z-.68f))));
  float ed=len(sub(v(x,y,z),EC));Ln*=.3f+.7f*ss(.17f,.29f,ed);
  // forehead arches
  if(y>.2f&&z>-.25f){float yy=y+.32f*x*x*1.4f-.16f*ss(.05f,.0f,x)*0;float f=yy*30+n*2.0f+ (x<.05f?0:0);float a=ss(.35f,.7f,sinf(f))*ss(.36f,.24f,x+n2*.08f)*ss(.30f,.36f,y);k=fmaxf(k,a);
   k=fmaxf(k,ss(.035f,.018f,fabsf(x-.0f)+n2*.02f)*ss(.34f,.42f,y));}
  {float f=y*21+x*5+n*2.2f;float a=ss(.4f,.75f,sinf(f+1.2f))*ss(.55f,.66f,x+n2*.08f)*ss(.42f,.3f,y)*ss(-.48f,-.36f,y);k=fmaxf(k,a);}
  if(!closedEyes){{float ly=lidY(v(x,y,z));k=fmaxf(k,.96f*(1-ss(.178f,.2f,ed))*(ly<0?1:1-ss(.008f,.026f,ly)));}float t=len(v((x-.17f)*1.2f,(y+.07f)*.8f,0));k=fmaxf(k,.8f*(1-ss(.02f,.05f,t))*ss(.4f,.5f,z));}
  else {float t=fabsf(y-(EC.y-.075f+1.7f*(x-.3f)*(x-.3f)));k=fmaxf(k,.97f*(1-ss(.014f,.03f,t))*(1-ss(.15f,.175f,fabsf(x-.3f)))*ss(.4f,.5f,z));Ln=fminf(Ln,.03f+.3f*fmaxf(0,ed-.19f));}
  // mouth line
  {float t=fminf(x<.012f&&y<-.16f&&y>-.31f?0:fmaxf(x-.012f,0)+(y<-.31f?-.31f-y:y>-.16f?y+.16f:0),fabsf(y-(-.315f-.045f*sinf(cl(x/.17f)*3.1416f)+.03f*x/.17f))+fmaxf(0,x-.17f));k=fmaxf(k,.93f*(1-ss(.008f,.02f,t))*ss(.5f,.6f,z));}
  // whisker dots
  for(int i=0;i<3;i++)for(int j=0;j<3;j++){float t=hypotf(x-(.13f+.055f*j),y-(-.19f-.045f*i-.008f*j));k=fmaxf(k,.75f*(1-ss(.006f,.013f,t))*ss(.5f,.6f,z));}
  float ei=earIn(p);if(y>.3f&&x>.33f){if(ei<.02f){c=mix(v(.80f,.40f,.32f),wh,.15f+.75f*ss(-.45f,-.05f,ei*4+n2*.4f));Ln=.07f+.05f*ss(-.4f,-.8f,ei*3);k=0;}else {float bkk=ss(.02f,.05f,ei)*ss(.36f,.5f,y);c=mix(c,o,1);k=fmaxf(k*(1-bkk),bkk*ss(.68f,.74f,y+n2*.06f));Ln=.05f;}}
  *L_=Ln;return mix(c,bk,k);}
 float x=fabsf(p.x),y=p.y,z=p.z;c=mix(o,o2,.3f+n*.8f);
 float w=ss(.30f,.18f,x+n*.14f)*ss(-.72f,-.5f,y)*ss(.1f,.2f,z);if(y<-.0f)w*=ss(.13f,.09f,x);w=fmaxf(w,ss(-.60f,-.70f,y+n*.08f));c=mix(c,wh,w);
 float leg=ss(.3f,.45f,z)*ss(.42f,.37f,x)*ss(.05f,-.1f,y);
 float a=ss(.35f,.7f,sinf(y*23+x*6+n*2.6f))*ss(.27f,.42f,x+n2*.1f)*ss(-.72f,-.6f,y);
 float b=ss(.55f,.85f,sinf(y*27+n*2.4f))*ss(.17f,.27f,x+n2*.06f)*ss(-.6f,-.5f,y);
 k=a*(1-leg)+b*leg;
 Ln=.095f+.06f*ss(.3f,.1f,x)*ss(-.1f,.2f,y);Ln*=1-.62f*ss(-.45f,-.66f,y);Ln*=1-.35f*leg;
 // toe gaps
 if(y<-.68f){float tx=z>.5f&&x<.42f?(x-.22f)/.082f:(x-.58f)/.066f;float g=fabsf(tx-roundf(tx));if(fabsf(tx)<1.4f&&z>.6f)k=fmaxf(k,.75f*(1-ss(.05f,.13f,g))*ss(-.68f,-.71f,y));Ln*=.7f;}
 *L_=Ln;return mix(c,bk,k);}
static V eyeShade(V p,V n,V vd){V h=sub(p,HC);float sx=h.x<0?-1:1;V q=sub(h,v(sx*EC.x,EC.y,EC.z));V ax=nrm(v(-sx*.03f,.02f,1));float c=dot(nrm(q),ax);float r=acosf(cl(c))/.98f;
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
  if(id==HEAD){if(!closedEyes&&dEye(p)<.012f)continue;if(dNose(p)<.006f)continue;}
  dTail(p);float Ln;V c=coat(p,id,&Ln);V g;
  if(id==HEAD){V h=sub(p,HC);g=sub(h,v(0,-.08f,.72f));g.y-=.25f*ss(.3f,.7f,fabsf(h.x));g=nrm(g);if(earIn(p)<.02f&&h.y>.3f&&fabsf(h.x)>.33f)g=nrm(v(h.x>0?-.5f:.5f,.55f,.7f));else if(h.y>.55f&&fabsf(h.x)>.4f)g=nrm(v(h.x*.5f,1,0));}
  else if(id==TAIL){int k=(int)fminf(tailU*TN,TN-1);g=nrm(sub(TQ[k+1],TQ[k]));}
  else g=nrm(v(p.x*.35f,-1,.12f));
  V ncl=v(noise(mul(p,16))-.5f,noise(mul(add(p,v(9,3,1)),16))-.5f,noise(mul(add(p,v(2,7,5)),16))-.5f);
  V nc2=v(noise(mul(p,48))-.5f,noise(mul(add(p,v(4,3,8)),48))-.5f,noise(mul(add(p,v(5,1,6)),48))-.5f);
  g=nrm(add(add(g,mul(ncl,.9f)),mul(nc2,.75f)));g=add(g,mul(v(R-.5f,R-.5f,R-.5f),.55f));
  g=nrm(sub(g,mul(n,dot(g,n))));
  float a=ao(p,n,occ),sh=shadow(add(p,mul(n,.03f)),KL,occ,5);float l=Ln*(.65f+.6f*R)*(1+.5f*(noise(mul(p,30))-.5f));float vv=.58f+.8f*R*R+.25f*(noise(mul(p,55)));
  float lift=.42f;V q=p;s[i].w=dens*(.8f+.6f*R);s[i].n=7;
  for(int k=0;k<7;k++){float t=k/6.f;V dir=nrm(add(mul(n,lift*(1-.75f*t)+.06f),mul(g,.75f+.25f*t)));dir.y-=.12f*t;s[i].p[k]=q;
   V nn=nrm(add(n,mul(g,.0f)));V li=light(nn,sh,a);float tl=dot(dir,KL),tv=dir.z;float sp=powf(cl(sqrtf(cl(1-tl*tl))*sqrtf(cl(1-tv*tv))-tl*-tv*0+tl*tv),24);
   float root=.10f+.98f*ss(.05f,.85f,t);V cc=mul(c,vv);cc=mix(cc,mul(add(cc,mul(v(.05f,.04f,.03f),cl(c.x*2.5f))),1.25f),t*t);V o=had(cc,mul(li,root));o=add(o,mul(v(1,.93f,.82f),.10f*sp*sh*t));s[i].c[k]=o;q=add(q,mul(dir,l/6));}
 }
 for(int i=0;i<count;i++)for(int k=0;k+1<s[i].n;k++){float t0=k/6.f,t1=(k+1)/6.f;line(s[i].p[k],s[i].p[k+1],s[i].w*(1-.75f*t0),s[i].w*(1-.75f*t1),s[i].c[k],s[i].c[k+1]);}
 free(s);}
static void surf(int show,int hold,int occ){int m=show|hold;
#pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){V d=v((x+.5f-W*.5f)/SC/7.f,-(y+.5f-H*.5f)/SC/7.f,-1);V o=v(.1f,CO.y,CO.z);d=nrm(d);o.x=.1f+0;float t=5.4f;/* orth offset matches proj */
  int hit=0;for(int i=0;i<110&&t<8.6f;i++){float e=map(add(o,mul(d,t)),m);if(e<.0012f){hit=1;break;}t+=e*.85f;}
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
  else{float Ln;dTail(p);c=had(coat(p,id,&Ln),li);c=mul(c,id==HEAD&&(!closedEyes&&dEye(p)<.03f)?.3f:.42f);
   if(id==HEAD&&earIn(p)<.02f)c=had(v(.75f,.36f,.30f),mul(li,.6f));}
  put(x,y,z,c,1);}}
static void whiskers(void){rs=777;for(int s=-1;s<=1;s+=2)for(int i=0;i<3;i++)for(int j=0;j<3;j++){V p=add(HC,v(s*(.13f+.055f*j),-.19f-.045f*i-.008f*j,.74f-.05f*j));V d=nrm(v(s*1.f,.22f-.2f*i+.08f*(rnd()-.5f),.25f));float L=.5f+.12f*rnd()-.06f*i;for(int k=0;k<24;k++){float t=k/24.f;V q=add(p,mul(d,L/24));d.y-=.012f;d.z-=.02f;V c=mul(v(1.2f,1.15f,1.08f),1);line(p,q,N*1.25f*(1-t)+.8f,N*1.25f*(1-t-.04f)+.8f,c,c);p=q;}}}
static void fuzz(int occ){int n=60000;for(int i=0;i<n;i++){rs=(i+3)*2654435761u;if(!rs)rs=1;rnd();rnd();V p=v(-.75f+1.5f*rnd(),-.35f+.95f*rnd(),-.2f+1.0f*rnd());int ok=1;for(int k=0;k<7;k++){float d=map(p,SCARF);if(k==0&&d>.1f){ok=0;break;}p=sub(p,mul(grad(p,SCARF,.003f),d));}if(!ok||fabsf(map(p,SCARF))>.004f)continue;V g=grad(p,SCARF,.004f);if(g.z<-.3f)continue;if(map(p,occ&~SCARF)<0)continue;dScarf(p);V col=((int)floorf(sv/7.f)&1)?v(.86f,.80f,.68f):v(.62f,.035f,.05f);V c=mul(had(col,light(g,shadow(add(p,mul(g,.02f)),KL,occ,6),ao(p,g,occ))),1.05f);V d=nrm(add(g,mul(v(rnd()-.5f,rnd()-.5f,rnd()-.5f),2.4f)));line(p,add(p,mul(d,.012f+.022f*rnd())),1,1,c,c);}
 // fringe
 for(int i=0;i<900;i++){rs=(i+11)*2654435761u;rnd();rnd();int b=i%9;float x0=-.125f+.031f*b+.018f*(rnd()-.5f);float yy=-.28f;V p=v(-.25f+x0+.12f*yy,yy,.60f-.16f*yy*yy+.03f*(rnd()-.5f));V d=v(.12f*(rnd()-.5f)*.6f,-1,-.12f);V c0=mul((b&1)?v(.86f,.80f,.68f):v(.62f,.035f,.05f),.6f+1.0f*rnd());for(int k=0;k<8;k++){V q=add(p,mul(d,.016f));d.x+=.12f*(rnd()-.5f);line(p,q,1.6f,1.6f,c0,c0);p=q;}}}
static void save(const char*f){int w=W/N,h=H/N;unsigned char*o=calloc((long)w*h,4);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){float r[3]={0,0,0},a=0;for(int j=0;j<N;j++)for(int i=0;i<N;i++){long k=(long)(y*N+j)*W+x*N+i;float al=A[k];a+=al;for(int c=0;c<3;c++){float q=C[k*3+c]*.92f;q=(q*(2.51f*q+.03f))/(q*(2.43f*q+.59f)+.14f);q=cl(q);q=q<=.0031308f?12.92f*q:1.055f*powf(q,1/2.4f)-.055f;r[c]+=q*al;}}
  unsigned char*p=o+4*((long)y*w+x);for(int c=0;c<3;c++)p[c]=a>0?cl(r[c]/a)*255+.5f:0;p[3]=a/(N*N)*255+.5f;}
 FILE*F=fopen(f,"wb");fprintf(F,"P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n",w,h);fwrite(o,4,(long)w*h,F);fclose(F);free(o);}
static void clr(void){for(long i=0;i<(long)W*H;i++){Z[i]=1e9;A[i]=0;C[i*3]=C[i*3+1]=C[i*3+2]=0;}}
int main(int c,char**a){int s=atoi(a[1]);N=atoi(a[2]);const char*which=a[3];W=H=s*N;initTail();SC=W/3.3f*1.f;KL=nrm(v(-.55f,.75f,.65f));FL=nrm(v(.8f,.1f,.6f));RL=nrm(v(.55f,.45f,-.75f));
 C=malloc(12L*W*H);Z=malloc(4L*W*H);A=malloc(4L*W*H);float q=W/2400.f;float wd=2.6f*q;float cn=1.f;int all=TAIL|BODY|HEAD|EYE|NOSE;
#define ON(x) strchr(which,x)
 if(ON('t')){clr();surf(TAIL,0,TAIL|BODY);fur(TAIL,1500000*cn,TAIL|BODY,v(.15f,-.85f,-.5f),v(1.35f,.65f,.2f),wd);save("tail.pam");}
 if(ON('b')){clr();surf(BODY,0,all);fur(BODY,3200000*cn,BODY|HEAD,v(-.85f,-.95f,-.5f),v(.85f,.75f,.95f),wd);save("body.pam");}
 if(ON('h')){clr();surf(HEAD|EYE|NOSE,0,HEAD|EYE|NOSE);fur(HEAD,4200000*cn,HEAD|EYE|NOSE,v(-1,.3f,-.5f),v(1,2,1.1f),wd);whiskers();save("head.pam");}
 if(ON('c')){closedEyes=1;clr();surf(HEAD|NOSE,0,HEAD|NOSE);fur(HEAD,4200000*cn,HEAD|NOSE,v(-1,.3f,-.5f),v(1,2,1.1f),wd);whiskers();save("blink.pam");closedEyes=0;}
 if(ON('s')){clr();RECEIVE=1;surf(SCARF,BODY,SCARF|BODY|HEAD);fuzz(SCARF|BODY|HEAD);save("scarf.pam");}
 if(ON('k')){clr();RECEIVE=1;surf(CAP,HEAD,CAP|HEAD);save("cap.pam");}
}
