// Everything the pet wears, except the scarf and the cap (pet.c). Included by pet.c.
// Head and face items live in head space, so they follow the head at every age.
// Medals, ribbons and clothes are built from the body's own distance field, so they follow the body.
enum{BOW,PHONES,GLASSES,GRAD,TOPHAT,CROWN,HEAD_ITEMS,MEDAL=HEAD_ITEMS,GOLD,TEAM,RIBBON,WEAR,SHIRT=WEAR,VEST,JACKET,GI,LABCOAT,ITEMS};
static const char*INAME[]={"bow","headphones","glasses","grad","tophat","crown","medal","gold-medal","team-medal","ribbon","shirt","vest","jacket","kimono","labcoat"};
static int itemK;static float itemAlpha=1;
static __thread int iP;static __thread V iQ; // which part was hit, and where in its own space
static V MC,MN;                              // chest anchor of the medals and its normal
#define PART(e,id,q) {float e_=(e);if(e_<d){d=e_;iP=id;iQ=q;}}
I V rx(V q,float a){float c=cosf(a),s=sinf(a);return v(q.x,c*q.y-s*q.z,s*q.y+c*q.z);}
I V ry(V q,float a){float c=cosf(a),s=sinf(a);return v(c*q.x+s*q.z,q.y,-s*q.x+c*q.z);}
I V rz(V q,float a){float c=cosf(a),s=sinf(a);return v(c*q.x-s*q.y,s*q.x+c*q.y,q.z);}
I float box(V p,V b,float r){V q=v(fabsf(p.x)-b.x+r,fabsf(p.y)-b.y+r,fabsf(p.z)-b.z+r);return len(v(fmaxf(q.x,0),fmaxf(q.y,0),fmaxf(q.z,0)))+fminf(fmaxf(q.x,fmaxf(q.y,q.z)),0)-r;}
I float tor(float x,float y,float R,float r){return hypotf(x-R,y)-r;}
I float star(float x,float y,float R){float a=atan2f(x,y),k=6.2832f/5;a=fabsf(a-k*roundf(a/k));float r=hypotf(x,y);float px=r*sinf(a),py=r*cosf(a);return (px*.809f+py*.588f)-R*.50f;} // approximate
I float seg2(float x,float y,float ax,float ay,float bx,float by,float*t){float h=cl(((x-ax)*(bx-ax)+(y-ay)*(by-ay))/((bx-ax)*(bx-ax)+(by-ay)*(by-ay)));if(t)*t=h;return hypotf(x-ax-(bx-ax)*h,y-ay-(by-ay)*h);}
I float line2(float x,float ax,float ay,float y,float bx,float by){return ((x-ax)*(by-ay)-(y-ay)*(bx-ax))/hypotf(bx-ax,by-ay);}
I float leaf2(float x,float y){float lx=fabsf(x),px=lx-.036f,py=y-.022f;float e=(hypotf((.82f*px+.57f*py)/.042f,(-.57f*px+.82f*py)/.021f)-1)*.02f;return fminf(e,fmaxf(lx-.007f,fmaxf(y-.012f,-.065f-y)));}

// ---- head ----
static float dBow(V h){float d=9;V b=mul(sub(h,v(.27f,.60f,.29f)),1/1.4f);b=rx(rz(b,.42f),.25f);float bb=len(b)-.42f;if(bb>.3f)return bb*1.4f;
 V a=absx(b);float cr=.010f*sinf(atan2f(b.y,a.x)*13)*ss(.03f,.14f,a.x);
 float hh=.045f+.42f*a.x-.35f*a.x*a.x,l=smax(smax(fabsf(b.y)-hh,a.x-.255f+.9f*b.y*b.y,.06f),fabsf(b.z)-.035f-.17f*a.x+.6f*a.x*a.x*.5f,.075f)*.8f+cr;
 PART(l,0,b);
 V t=sub(a,v(.03f,-.02f,-.02f));t=rz(t,.42f);float w=.035f+.16f*fmaxf(-t.y,0);float tl=smax(smax(fabsf(t.x+.02f*sinf(t.y*20))-w,fabsf(t.z+.03f*sinf(t.y*16))-.014f,.015f),fmaxf(t.y,-t.y-.27f+.35f*fabsf(t.x)),.015f)*.8f;PART(tl,1,b);
 PART(box(b,v(.052f,.068f,.075f),.045f)+.006f*sinf(b.x*150)*ss(.07f,.02f,fabsf(b.y)),2,b);return d*1.4f;}
static float dPhones(V h){float d=9;V q=absx(h);
 float r=hypotf(h.x/.80f,(h.y+.02f)/.74f),bz=h.z-.19f;float R=(r-1)*.76f;
 PART(fmaxf(smax(fabsf(R)-.026f,fabsf(bz)-.055f,.03f),-h.y-.02f),0,h);
 PART(smax(smax(fabsf(R+.026f)-.034f,fabsf(bz)-.078f,.035f),.40f-h.y,.05f),1,h);
 V c=sub(q,v(.80f,-.06f,.17f));c=rz(c,.10f);c=ry(c,.25f);float rr=hypotf(c.y,c.z);
 PART(tor(rr,c.x+.02f,.13f,.068f),1,c);
 float sh=smax(rr-.185f,fabsf(c.x-.07f)-.055f,.05f);sh=smin(sh,smax(rr-.115f,fabsf(c.x-.12f)-.035f,.03f),.02f);PART(sh,2,c);
 return d;}
I float gz(float x){return .795f-.42f*x*x;}
static float dGlasses(V h){float d=9;V q=absx(h);float x=q.x-.30f,y=h.y-.035f,dz=(h.z-gz(q.x))*.92f;
 float ex=.225f+.06f*y,ey=.178f;float n=powf(powf(fabsf(x)/ex,3.2f)+powf(fabsf(y)/ey,3.2f),1/3.2f);float s2=(n-1)*.185f;
 PART(smax(fabsf(s2-.012f)-.024f,fabsf(dz)-.030f,.022f),0,h);
 PART(smax(s2,fabsf(dz)-.010f,.01f),1,v(x*(h.x<0?-1:1),y,h.x<0?-1:1));
 float by=h.y-.085f-.05f*cosf(cl(q.x/.1f)*1.57f);PART(smax(hypotf(by,dz)-.026f,q.x-.1f,.01f),0,h);
 float t;PART(cap(q,v(.515f,.10f,gz(.515f)),v(.80f,.12f,.12f),.026f,.022f,&t),0,h);
 PART(ell(sub(q,v(.548f,.125f,gz(.548f)+.036f)),v(.020f,.010f,.010f)),2,h);return d;}
static float dGrad(V h){float d=9;V q=rz(rx(sub(h,v(0,.42f,.10f)),-.36f),.10f);
 float c=ell(q,v(.45f,.36f,.45f));c=smax(c,.0f-q.y,.03f);c=smax(c,q.y-.33f,.03f);PART(c,0,q);
 PART(smax(fabsf(ell(q,v(.45f,.36f,.45f)))-.018f,fabsf(q.y-.03f)-.03f,.015f),1,q);
 V b=ry(sub(q,v(0,.355f,0)),.62f);PART(box(b,v(.42f,.020f,.42f),.014f),2,b);
 PART(ell(sub(q,v(0,.385f,0)),v(.042f,.026f,.042f)),3,q);
 V e=v(.395f,.383f,.21f);PART(cap(q,v(0,.39f,0),e,.013f,.013f,0),4,q);
 // the tassel hangs straight down in head space, clear of the board
 V eh=add(rx(rz(e,-.10f),.36f),v(0,.42f,.10f));V t=sub(h,add(eh,v(.02f,0,.02f)));
 PART(cap(t,v(-.02f,0,-.02f),v(.0f,-.13f,.0f),.012f,.012f,0),4,t);
 PART(ell(sub(t,v(0,-.15f,0)),v(.034f,.036f,.034f)),4,t);
 float rr=hypotf(t.x,t.z),az=atan2f(t.x,t.z);float w=.028f+.10f*(-t.y-.17f);PART(smax(rr-w-.004f*sinf(az*14),fabsf(t.y+.25f)-.085f,.008f)*.8f,5,t);
 return d;}
static float dTophat(V h){float d=9;V q=rz(rx(sub(h,v(-.03f,.60f,.12f)),-.13f),.13f);float r=hypotf(q.x,q.z);
 float R=.245f+.10f*(q.y-.2f)*(q.y-.2f)*2.2f;PART(smax(smax(r-R,q.y-.43f,.022f),-q.y-.04f,.01f)*.9f,0,q);
 PART(smax(fabsf(r-R-.006f)-.010f,fabsf(q.y-.075f)-.052f,.008f)*.9f,1,q);
 float by=q.y-.10f*(r-.24f)*0-.75f*fmaxf(0,fabsf(q.x)-.2f)*fmaxf(0,fabsf(q.x)-.2f)*1.6f;PART(smax(r-.40f,fabsf(by)-.016f,.02f)*.85f,2,q);
 V b=sub(rz(q,0),v(.17f,.075f,.19f));b=ry(b,-.72f);V ab=absx(b);PART(smax(smax(fabsf(b.y)-.022f-.42f*ab.x,ab.x-.085f,.02f),fabsf(b.z)-.022f,.02f)*.8f,1,q);return d;}
static float dCrown(V h){float d=9;V q=rz(rx(sub(h,v(0,.555f,.07f)),-.10f),-.07f);float r=hypotf(q.x,q.z),az=atan2f(q.x,q.z);
 float k=az/(6.2832f/8),f=k-roundf(k);float top=.13f+.17f*powf(1-2*fabsf(f),1.25f);float R=.315f+.17f*q.y;
 PART(smax(smax(fabsf(r-R)-.014f,(q.y-top)*.62f,.014f),-q.y-.03f,.01f)*.85f,0,q);
 PART(hypotf(r-R,q.y-.0f)-.026f,0,q);PART(hypotf(r-R,q.y-.105f)-.015f,0,q);
 float a0=roundf(k)*(6.2832f/8),Rt=.315f+.17f*.315f;PART(len(sub(q,v(sinf(a0)*Rt,.315f,cosf(a0)*Rt)))-.032f,0,q);
 V g=ry(q,-a0);g=sub(g,v(0,.053f,.315f+.17f*.053f+.012f));PART(ell(g,v(.034f,.034f,.022f)),((int)roundf(k)+8)&1?2:1,g);
 PART(ell(sub(q,v(0,.02f,0)),v(.295f,.20f,.295f))+.012f*cosf(az*8),3,q);return d;}

// ---- chest ----
#define CHEST .068f
static float dLanyard(V p,float b,float w,V*out){V q=absx(p);float t,yk=G->ny,k=G->ns;float x1=.34f*k,y1=.47f*k+yk;
 float s=line2(q.x,.018f,MC.y+.15f*k,p.y,x1,y1),lim=smax(fabsf(s)-w,MC.y+.13f*k-p.y,.004f);if(p.z<0)lim=.3f;(void)t;*out=v(s/w,p.x,p.y);return smax(lim,fabsf(b-CHEST+.012f)-.009f,.008f);}
static float dMedal(V p){float d=9,k=G->ns;float b=dBody(p);V o;float l=dLanyard(p,b,.047f*k,&o)*.8f;PART(l,0,o);
 V q=sub(p,MC);q=mul(rx(q,asinf(cl(fabsf(MN.y)))*(MN.y<0?-1:1)),1/k);float R=itemK==GOLD?.165f:.15f;float r=hypotf(q.x,q.y);
 PART(tor(hypotf(q.x,q.y-R-.018f),q.z,.026f,.009f)*k,1,q);
 float rim=itemK==GOLD?.006f*cosf(atan2f(q.x,q.y)*20):0;float disc=smax(r-R-rim,fabsf(q.z)-.024f,.014f);
 float in=smax(r-R+.026f,.014f-q.z,.006f);disc=smax(disc,-in,.006f);
 float em=itemK==GOLD?9:smax(star(q.x,q.y,R*.72f),fabsf(q.z)-.026f+.05f*r,.008f);
 if(itemK==GOLD){float g=fminf(seg2(q.x,q.y,.004f,-.062f,.004f,.066f,0)-.019f,fminf(seg2(q.x,q.y,.004f,.066f,-.036f,.036f,0)-.016f,seg2(q.x,q.y,-.036f,-.066f,.044f,-.066f,0)-.015f));em=smax(g,fabsf(q.z)-.024f,.008f);}
 PART(smin(disc,em,.006f)*k*.9f,2,q);return d;}
static float dTeam(V p){float d=9,k=G->ns*1.3f;V q=mul(rx(sub(p,MC),asinf(cl(fabsf(MN.y)))*(MN.y<0?-1:1)),1/k);
 PART(box(sub(q,v(0,.155f,0)),v(.105f,.082f,.017f),.012f)*k,0,q);
 PART(box(sub(q,v(0,.235f,.004f)),v(.118f,.017f,.024f),.012f)*k,1,q);
 PART(box(sub(q,v(0,.066f,.0f)),v(.04f,.012f,.018f),.01f)*k,1,q);
 V s=sub(q,v(0,-.055f,0));float r=hypotf(s.x,s.y);PART(smax(star(s.x,s.y,.135f),fabsf(s.z)-.036f+.20f*r,.012f)*k*.9f,2,s);
 PART(ell(sub(s,v(0,0,.03f)),v(.042f,.042f,.02f))*k,3,s);PART(tor(r,s.z-.026f,.045f,.010f)*k,1,s);return d;}
static float dRibbon(V p){float d=9,k=G->ns*1.12f;V q=mul(sub(p,MC),1/k);float b=dBody(p)-CHEST;if(p.z<0)return .3f;
 // two straight strokes that cross, tangent to the loop above them
 float w=.036f;for(int s=0;s<2;s++){float x=s?-q.x:q.x,t,n=line2(x,-.115f,-.21f,q.y,.063f,.06f);float e=smax(seg2(x,q.y,-.133f,-.24f,.063f,.06f,&t)-w,-q.y-.205f+.5f*x*(x>0?0:1)+.06f*0,.004f);
  float off=s?.018f*ss(.09f,.05f,fabsf(q.y+.03f)):0;PART(smax(e*k,fabsf(b-off)-.009f,.007f)*.7f,s,v(n/w,q.y,0));}
 {float r=hypotf(q.x,q.y-.1f);float e=smax(fabsf(r-.075f)-w,.058f-q.y,.004f);PART(smax(e*k,fabsf(b)-.009f,.007f)*.7f,0,v((r-.075f)/w,q.y,0));}
 return d;}

// ---- clothes ----
static __thread float bodyD;
// half-width of the front opening, and the height where it closes
I float cy_(float y){return (y-G->ny)/G->ns;} // height on the chest, the same scale for every age
static float opening(int K,float y){y=cy_(y);if(K==VEST)return .012f+.62f*fmaxf(0,y-.13f);if(K==JACKET)return .10f+.10f*fmaxf(0,y);if(K==LABCOAT)return .075f+.40f*fmaxf(0,y+.05f)+.10f*fmaxf(0,-.1f-y);return 0;}
static float dCloth(V p){int K=itemK;float d=9,k=G->ns,t;V q=absx(p);float T=dTorso(p),L=dLeg(p,&t),y=cy_(p.y);
 if(fminf(T,L)>.35f)return fminf(T,L)-.2f;
 float off=(K==SHIRT?.050f:K==VEST?.058f:K==GI?.060f:K==JACKET?.068f:.062f)+.030f*ss(.15f,-.05f,p.z)+.012f*ss(.3f,.45f,q.x);
 float hem=(K==SHIRT?-.36f:K==VEST?-.33f:K==JACKET?-.30f:K==GI?-.46f:-.60f);hem=hem*.5f+(hem*k+G->ny*.55f)*.5f;
 float sl=K==SHIRT?.42f:K==GI?.60f:K==JACKET?.74f:.72f,Lk=len(sub(G->lb,G->la));
 float f=(noise(v(p.x*7+3,p.y*13,p.z*6))-.5f)*.030f+(noise(v(p.x*15,p.y*24+5,p.z*12))-.5f)*.010f;if(K==VEST)f*=.35f;if(K==SHIRT)f*=.7f;
 float B=T;if(K==LABCOAT||K==GI)B=smin(B,dHaunch(p)+(K==GI?.02f:0),.14f);
 float e=B-off+f;float front=ss(-.05f,.1f,p.z),fx=q.x-.02f;(void)fx;
 // raised edges: lapels, bands, plackets
 float ox=opening(K,p.y);
 if(K==LABCOAT){float w=.13f*ss(-.12f,.12f,y)+.10f*ss(.1f,.2f,y);e-=.016f*front*(1-ss(w-.012f,w,q.x-ox))*ss(-.14f,-.10f,y);
  float bx=p.x-(ox+.05f);for(int i=0;i<3;i++){float r=hypotf(bx,y+.17f+.115f*i);e-=.014f*front*(1-ss(.016f,.022f,r));}}
 if(K==JACKET){e-=.012f*front*(1-ss(.045f,.055f,q.x-ox));for(int i=0;i<4;i++){float r=hypotf(q.x-ox-.026f,y-.19f+.115f*i);e-=.014f*front*(1-ss(.014f,.020f,r));}
  e-=.010f*ss(hem+.075f,hem+.068f,p.y);{float px=q.x-.27f*k,py=y-.13f;e-=.010f*front*(1-ss(0,.008f,fmaxf(fabsf(px)-.065f,fabsf(py)-.035f-.02f*(1-fabsf(px)/.065f))));}}
 if(K==VEST){e-=.010f*(1-ss(.020f,.028f,front>0?fmaxf(0,q.x-ox):1));e-=.007f*(1-ss(.036f,.042f,fabsf(q.x-.235f*k)))*front;e-=.007f*(1-ss(.036f,.042f,fabsf(y+.13f)));}
 if(K==GI){float x0=p.x+.02f;float l1=line2(x0,-.17f,-.42f,y,.36f,.42f);e-=.016f*front*ss(-.004f,.004f,l1*-1);e-=.012f*front*(1-ss(.036f,.042f,fabsf(l1+.04f)));
  float l2=line2(-x0,-.17f,-.42f,y,.36f,.42f);if(l1>0)e-=.012f*front*(1-ss(.036f,.042f,fabsf(l2+.04f)));}
 if(K==SHIRT)e-=.008f*ss(hem+.045f,hem+.038f,p.y);
 e=smax(e,hem-p.y+.02f*sinf(p.x*9),.022f);
 e=smax(e,y-(K==SHIRT?.40f:.47f),.022f);
 if(K==VEST)e=smax(e,-(L-.040f),.03f);
 if((K==VEST||K==JACKET||K==LABCOAT)&&p.z>0)e=smax(e,ox-q.x,.018f);
 if(K==GI&&p.z>0){float v2=.62f*(y-.20f);e=smax(e,fminf(v2-q.x,.2f),.015f);}
 PART(e*.8f,0,p);
 if(K!=VEST){float cu=K==SHIRT?.055f:.075f;float wide=K==GI?.045f*t:K==LABCOAT?.016f:0;float s=L-off-.008f-wide+f*1.2f;s-=.010f*ss(sl*Lk-cu-.004f,sl*Lk-cu+.004f,t*Lk);
  s=smax(s,(t-sl)*Lk,.022f);if(p.y>G->la.y+.02f)s=fmaxf(s,B-off-.02f);if(K==JACKET||K==LABCOAT)if(p.z>0)s=smax(s,ox*.8f-q.x,.018f);
  if(s<e){float m=smin(e,s,.03f);PART(m*.8f,1,v(p.x,t,p.z));}else {float m=smin(e,s,.03f)*.8f;if(m<d)d=m;}}
 if(K==LABCOAT){float u=T-.028f;u=smax(u,fabsf(y+.02f)-.44f,.01f);u=smax(u,q.x-.36f*k,.01f);if(p.z<0)u=.3f;float bt=0;for(int i=0;i<4;i++)bt=fmaxf(bt,1-ss(.012f,.017f,hypotf(p.x,y-.20f+.11f*i)));u-=.010f*bt+.006f*(1-ss(.028f,.032f,q.x));PART(u*.8f,2,v(p.x,y,bt));
  // pens in the chest pocket
  V c=sub(p,v(.27f*k,G->ny+.10f*k,0));float pk=fmaxf(fabsf(c.x)-.07f*k,fabsf(c.y+.03f*k)-.065f*k);if(p.z>0){PART(smax(pk,fabsf(T-off-.012f)-.012f,.01f)*.8f,3,c);
   for(int i=0;i<2;i++){float px=c.x+(i?.022f:-.026f)*k;PART(smax(hypotf(px,T-off-.024f)-.014f*k,fabsf(c.y-.045f*k)-.052f*k,.012f)*.8f,4+i,c);}}}
 if(K==JACKET){float u,w;V n=mul(sub(p,v(0,G->ny,G->nz)),1/k);float r=ring(n,v(0,.36f,.09f),.455f,.41f,.105f,.10f,0,&u,&w);float bp=noise(mul(p,34))*.022f+noise(mul(p,60))*.010f;r=(r-bp)*k;if(p.z>0)r=smax(r,(.05f-fabsf(n.x))*k,.05f);PART(r*.7f,6,p);}
 if(K==GI){float bw=.046f*k,by=.045f;float yy=(y-by)*k;float r=smax(fabsf(yy)-bw,fabsf(T-off-.012f-.018f*front)-.012f-.018f*front,.012f);PART(r*.8f,7,v(p.x,yy,0));
  V c=v(p.x,(y-by)*k,0);float z=T-off-.066f;PART(ell(v(c.x,c.y,z),v(.075f*k,.062f*k,.045f)),7,v(p.x,yy*1.0f,1));
  for(int i=-1;i<=1;i+=2){float h=-c.y,ax=.035f*i+.30f*i*h*(1-.3f*h);float lx=p.x-ax*1.0f;float zz=fminf(T,L-.012f)-off-.056f;float e2=smax(fabsf(lx)-.040f*k,fmaxf(h-(.30f+.03f*i)*k,-h),.008f);PART(smax(e2,fabsf(zz)-.013f,.010f)*.75f,8,v(lx,h,0));}}
 return d;}
static float dItem(V p){if(itemK<HEAD_ITEMS){V h=hsp(p);float bb=len(sub(h,v(0,.35f,.2f)))-1.05f;if(bb>.4f)return bb*G->hs;float d;
  switch(itemK){case BOW:d=dBow(h);break;case PHONES:d=dPhones(h);break;case GLASSES:d=dGlasses(h);break;case GRAD:d=dGrad(h);break;case TOPHAT:d=dTophat(h);break;default:d=dCrown(h);}
  return d*.85f*G->hs;}
 if(itemK>=WEAR)return dCloth(p);
 float bb=len(sub(p,v(0,MC.y+.2f,.2f)))-.75f*G->ns;if(bb>.4f)return bb;
 return (itemK==TEAM?dTeam(p):itemK==RIBBON?dRibbon(p):dMedal(p))*.85f;}
static int itemInit(const char*n){int k=-1;for(int i=0;i<ITEMS;i++)if(!strcmp(n,INAME[i]))k=i;if(k<0)return k;itemK=k;itemAlpha=1;
 float y=G->ny+(k==TEAM?.0f:k==RIBBON?.03f:-.06f)*G->ns,z=1.6f;for(int i=0;i<200;i++){float d=dBody(v(0,y,z));if(d<.0005f)break;z-=d*.8f;}
 V p=v(0,y,z);const float h=.03f;MN=nrm(v(0,dBody(v(0,y+h,z))-dBody(v(0,y-h,z)),dBody(v(0,y,z+h))-dBody(v(0,y,z-h))));MC=add(p,mul(MN,CHEST+.012f));return k;}

// ---- materials ----
#define WEAVE(f) (.88f+.12f*sinf((p.x+p.y)*f)*sinf((p.x-p.y)*f))
I V metal(V tint,V n,V d,V li,float a){V R=sub(d,mul(n,2*dot(d,n)));return add(mul(had(tint,env(R)),(.35f+.65f*a)*1.15f),mul(had(tint,li),.42f));}
I V gloss(V c,V li,V n,V d,float sh,float pw,float k){V h=nrm(sub(KL,d));return add(had(c,li),mul(v(1,.97f,.92f),k*powf(cl(dot(n,h)),pw)*sh));}
#define STITCH(x,w,u) ((1-ss(w,w+.004f,fabsf(x)))*ss(-.2f,.2f,sinf((u)*170)))
static V itemShade(V p,V n,V d,V li,float a,float sh){int P=iP,K=itemK;V q=iQ;V gold=v(1.0f,.50f,.09f),silver=v(.80f,.82f,.86f);
 if(K==BOW){V c=P==2?v(.72f,.10f,.27f):v(.86f,.17f,.36f);if(P<2){float u=q.x*13,w=q.y*13;if((int)(floorf(u+.5f)+floorf(w+.5f))%2==0&&hypotf(u-floorf(u+.5f),w-floorf(w+.5f))<.27f)c=v(.95f,.80f,.82f);}c=mul(c,WEAVE(500));return mul(gloss(c,li,n,d,sh,9,.10f),.5f+.5f*a);}
 if(K==PHONES){if(P==1)return mul(had(mul(v(.90f,.82f,.68f),.94f+.12f*noise(mul(p,60))),li),.55f+.45f*a);V c=v(.30f,.12f,.62f);if(P==2){float r=hypotf(q.y,q.z);if(r<.085f&&q.x>.1f)c=v(.92f,.62f,.16f);}return mul(gloss(c,li,n,d,sh,60,.55f),.6f+.4f*a);}
 if(K==GLASSES){if(P==2)return metal(gold,n,d,li,a);if(P==0)return gloss(v(.62f,.03f,.05f),li,n,d,sh,70,.7f);
  float g=ss(-.18f,.18f,q.y);V c=mix(v(.060f,.032f,.034f),v(.010f,.010f,.018f),g);float s=q.x*.8f+q.y;float st=ss(.045f,.055f,s)*ss(.125f,.115f,s)+.6f*ss(.145f,.155f,s)*ss(.175f,.165f,s);st*=ss(-.16f,.14f,q.y);c=add(c,mul(v(.55f,.62f,.75f),.55f*st));V R=sub(d,mul(n,2*dot(d,n)));return add(c,mul(env(R),.05f));}
 if(K==GRAD){if(P==4||P==5||P==3){V c=v(.86f,.52f,.08f);if(P==5)c=mul(c,.75f+.35f*sinf(atan2f(q.x,q.z)*14));return gloss(c,li,n,d,sh,14,.15f);}V c=v(.030f,.034f,.075f);if(P==1)c=v(.55f,.34f,.06f);if(P==2){float e=fmaxf(fabsf(q.x),fabsf(q.z));c=mix(c,v(.5f,.32f,.06f),STITCH(e-.385f,.004f,q.x+q.z)*.8f);}return gloss(mul(c,WEAVE(420)),li,n,d,sh,10,.05f);}
 if(K==TOPHAT){if(P==1)return gloss(mul(v(.66f,.03f,.07f),.9f+.1f*sinf(q.y*700)),li,n,d,sh,12,.14f);V c=v(.022f,.020f,.030f);V R=sub(d,mul(n,2*dot(d,n)));return add(gloss(c,li,n,d,sh,16,.16f),mul(env(R),.035f*a));}
 if(K==CROWN){if(P==0)return metal(gold,n,d,li,a);if(P==3)return mul(had(mul(v(.45f,.015f,.05f),.8f+.4f*noise(mul(p,120))),li),.5f+.5f*a);V R=sub(d,mul(n,2*dot(d,n)));V c=P==1?v(.75f,.01f,.05f):v(.02f,.22f,.75f);return add(gloss(c,li,n,d,sh,80,.9f),mul(env(R),.10f));}
 if(K==MEDAL||K==GOLD){if(P==0){float s=q.x;V c=K==GOLD?(fabsf(s)<.33f?v(.90f,.88f,.84f):s<0?v(.70f,.03f,.05f):v(.03f,.12f,.50f)):(fabsf(s)<.28f?v(.92f,.70f,.12f):v(.05f,.20f,.62f));return mul(gloss(mul(c,.92f+.08f*sinf(q.z*500)),li,n,d,sh,10,.06f),.6f+.4f*a);}
  V c=K==GOLD?v(1.f,.54f,.08f):v(1.f,.47f,.11f);return metal(c,n,d,li,a);}
 if(K==TEAM){if(P==0){float s=q.x/.105f;s=fabsf(s);V c=s<.2f?v(.90f,.86f,.76f):s<.62f?v(.03f,.34f,.22f):s<.8f?v(.92f,.62f,.10f):v(.03f,.34f,.22f);return gloss(mul(c,.92f+.08f*sinf(q.y*600)),li,n,d,sh,10,.06f);}
  if(P==3){V R=sub(d,mul(n,2*dot(d,n)));return add(gloss(v(.02f,.42f,.24f),li,n,d,sh,70,.8f),mul(env(R),.09f));}return metal(P==2?silver:gold,n,d,li,a);}
 if(K==RIBBON){V c=v(.02f,.42f,.46f);if(fabsf(fabsf(q.x)-.8f)<.07f)c=v(.80f,.86f,.80f);c=mul(c,.93f+.07f*sinf(q.y*520));return mul(gloss(c,li,n,d,sh,8,.14f),.55f+.45f*a);}
 // clothes
 float y=cy_(p.y),x=p.x,ax=fabsf(x),ox=opening(K,p.y),k=G->ns;V c;float wv=WEAVE(330);
 if(K==SHIRT){V m=v(.02f,.36f,.40f);c=m;V cream=v(.88f,.83f,.70f);if(P==1){float t=q.y;if(t>.42f-.055f/.0001f*0-.06f)c=cream;}
  if(P==0&&p.z>0){float s=.42f;float e=leaf2(x*s/k,(y-.085f)*s);if(e<0)c=cream;}
  if(y>.33f)c=cream;wv=.93f+.07f*sinf(p.x*520)*sinf(p.y*260);return mul(had(mul(c,wv),li),.6f+.4f*a);}
 if(K==VEST){c=v(.52f,.80f,.03f);int st=(fabsf(ax-.235f*k)<.038f&&p.z>0)||fabsf(y+.13f)<.038f;int pipe=p.z>0&&ax-ox<.022f;if(dLeg(p,0)<.075f)pipe=1;if(p.y<0&&0)pipe=1;
  if(st){V R=sub(d,mul(n,2*dot(d,n)));float h=.9f+.1f*sinf(p.x*300)*sinf(p.y*300);return add(mul(had(v(.62f,.65f,.68f),li),h),mul(env(R),.05f));}
  if(pipe)c=v(.95f,.24f,.02f);if(p.z>0&&ax<.016f&&y<.14f)c=mul(v(.25f,.26f,.28f),.7f+.5f*(sinf(y*260)>0));return mul(gloss(mul(c,.94f+.06f*sinf(p.x*240)*sinf(p.y*240)),li,n,d,sh,14,.05f),.6f+.4f*a);}
 if(K==JACKET){if(P==6)return mul(had(mul(v(.88f,.80f,.66f),.75f+.4f*noise(mul(p,50))),li),.45f+.55f*a);c=v(.055f,.135f,.30f);float tw=.80f+.28f*(.5f+.5f*sinf((p.x*.8f+p.y)*330));tw*=.85f+.3f*noise(mul(p,18));
  float s=0;if(P==0&&p.z>0){s=fmaxf(STITCH(ax-ox-.048f,.003f,p.y),STITCH(ax-ox-.008f,.003f,p.y));for(int i=0;i<4;i++)if(hypotf(ax-ox-.026f,y-.19f+.115f*i)<.018f)return metal(v(.9f,.45f,.2f),n,d,li,a);
   float px=ax-.27f*k,py=y-.13f;float e=fmaxf(fabsf(px)-.065f,fabsf(py)-.035f-.02f*(1-fabsf(px)/.065f));s=fmaxf(s,STITCH(e+.010f,.003f,p.x+p.y));}
  if(P==1)s=fmaxf(s,STITCH((q.y-.74f)*.8f+.082f,.003f,p.x));c=mix(mul(c,tw),v(.80f,.42f,.10f),.9f*s);return mul(had(c,li),.55f+.45f*a);}
 if(K==GI){if(P>=7){c=v(.018f,.017f,.020f);float s=0;if(P==7&&!q.z)s=fabsf(sinf(q.y*220));if(P==8){s=fabsf(sinf(q.x*220));if(q.y>.20f*k&&q.y<.235f*k)c=v(.85f,.55f,.08f);}return gloss(mul(c,1+.8f*s),li,n,d,sh,10,.06f);}
  c=v(.84f,.83f,.80f);float g=.90f+.10f*sinf(p.x*210)*sinf(p.y*210);if(P==0&&p.z>0){float x0=x+.02f,l1=line2(x0,-.17f,-.42f,y,.36f,.42f),l2=line2(-x0,-.17f,-.42f,y,.36f,.42f);float s=0;for(int i=0;i<4;i++){s=fmaxf(s,1-ss(.001f,.004f,fabsf(l1+.018f+.015f*i)));if(l1>0)s=fmaxf(s,1-ss(.001f,.004f,fabsf(l2+.018f+.015f*i)));}c=mul(c,1-.22f*s);}return mul(had(mul(c,g),li),.55f+.45f*a);}
 // lab coat
 if(P==2){c=v(.22f,.45f,.72f);if(q.z>.5f)c=v(.85f,.85f,.82f);return mul(had(mul(c,.94f+.06f*sinf(p.x*400)),li),.5f+.5f*a);}
 if(P>=4)return gloss(P==4?v(.70f,.03f,.05f):v(.03f,.12f,.50f),li,n,d,sh,50,.5f);
 c=v(.86f,.87f,.88f);{float s=0;if(P==0&&p.z>0){s=STITCH(ax-ox-.012f,.002f,p.y);for(int i=0;i<3;i++)if(hypotf(x-ox-.05f,y+.17f+.115f*i)<.019f)return gloss(v(.10f,.22f,.42f),li,n,d,sh,40,.4f);}if(P==3&&q.y>.012f*k)s=.5f;c=mul(c,1-.3f*s);}
 return mul(had(mul(c,.97f+.03f*wv),li),.55f+.45f*a);}
static V eggShade(V p,V n,V d,V li,float a,float sh){V q=sub(p,v(0,.33f,0));{float c=cosf(.10f),s=sinf(.10f);q=v(c*q.x-s*q.y,s*q.x+c*q.y,q.z);}float n1=noise(mul(p,5)),n2=noise(mul(p,19)),x=fabsf(q.x);
 V c=mix(v(.86f,.70f,.46f),v(.90f,.80f,.62f),n1);c=mix(c,v(.80f,.36f,.08f),.55f*ss(.1f,-.75f,q.y+.3f*(n1-.5f)));
 float k=0;for(int i=0;i<6;i++){float x0=(i&1)?.30f:.12f,y0=-.62f+.25f*i,w=ss(x0*(1-.09f*i),x0*(1-.09f*i)+.35f,x)*(.062f-.005f*i);float e=fabsf(q.y-y0+.16f*(x-.3f)+.05f*(n1-.5f)+.03f*(n2-.5f))-w;k=fmaxf(k,ss(.006f,-.006f,e)*(w>.002f));}
 for(int i=0;i<3;i++){float e=fabsf(q.y-.86f+.10f*i+x*x*(1.2f+i)+.02f*(n2-.5f))-.022f*ss(.17f+.03f*i,.05f,x);if(q.z>0)k=fmaxf(k,ss(.005f,-.005f,e)*ss(.2f+.03f*i,.16f,x));}
 c=mix(c,v(.13f,.055f,.025f),.9f*k);{float s=0;for(int o=0;o<2;o++){float F=o?34:20;V w=mul(p,F);V i=v(floorf(w.x),floorf(w.y),floorf(w.z));float r=hs(i.x,i.y,i.z);if(r>.80f){V g=sub(w,add(i,v(.5f,.5f,.5f)));s=fmaxf(s,1-ss(.22f,.34f,len(g)));}}c=mix(c,v(.42f,.18f,.06f),.65f*s*(1-k));}
 c=mul(c,.97f+.05f*noise(mul(p,110)));V R=sub(d,mul(n,2*dot(d,n)));float F=.03f+.35f*powf(1-cl(-dot(d,n)),4);li=add(mul(li,.92f),v(.07f,.045f,.025f));return add(gloss(c,li,n,d,sh,28,.16f),mul(env(R),F*.35f*a));}
