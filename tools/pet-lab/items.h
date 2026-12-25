// Everything the pet can wear, modelled in cub space so that it follows every age.
enum{NONE,SCARF,CAP,BOW,HEADPHONES,GLASSES,GRAD,MEDAL,TOPHAT,CROWN,RIBBON,TEAMMEDAL,GOLDMEDAL,SHIRT,VEST,JACKET,KIMONO,LABCOAT,HALO,EGG,CRACKED,APPLE,BANANA,CARROT,FISH,BREAD,COOKIE,NITEMS};
static const char*ITEM_NAMES[NITEMS]={"none","scarf","cap","bow","headphones","glasses","grad","medal","tophat","crown","ribbon","team-medal","gold-medal","shirt","vest","jacket","kimono","labcoat","halo","egg","cracked","apple","banana","carrot","fish","bread","cookie"};
I int isFood(int i){return i>=APPLE&&i<=COOKIE;}
static int curItem=0;
I int onHead(int i){return i==CAP||i==BOW||i==HEADPHONES||i==GLASSES||i==GRAD||i==TOPHAT||i==CROWN;}
static __thread int part;static __thread V iq; // material index and local coords of the last item hit
#define PICK(D,P) {float e_=(D);if(e_<d){d=e_;part=P;}}
I float box(V p,V b,float r){V q=v(fabsf(p.x)-b.x,fabsf(p.y)-b.y,fabsf(p.z)-b.z);return len(v(fmaxf(q.x,0),fmaxf(q.y,0),fmaxf(q.z,0)))+fminf(fmaxf(q.x,fmaxf(q.y,q.z)),0)-r;}
I V rotz(V p,float a){float c=cosf(a),s=sinf(a);return v(c*p.x-s*p.y,s*p.x+c*p.y,p.z);}
I V rotx(V p,float a){float c=cosf(a),s=sinf(a);return v(p.x,c*p.y-s*p.z,s*p.y+c*p.z);}
I float torso(V p){return smin(ell(sub(p,v(0,-.08f,-.02f)),v(.53f,.72f,.46f)),ell(sub(p,v(0,.2f,.2f)),v(.36f,.4f,.3f)),.2f);}
I float star(float x,float y,float r){float a=atan2f(x,y),k=6.2832f/5;a-=k*roundf(a/k);float rr=hypotf(x,y);float px=rr*cosf(a),py=rr*fabsf(sinf(a));float ex=r*.45f*cosf(k/2)-r,ey=r*.45f*sinf(k/2);float t=((px-r)*ex+py*ey)/(ex*ex+ey*ey);float side=(px-r)*ey-py*ex;float d=hypotf(px-r-ex*cl(t),py-ey*cl(t));return side<0?-d:d;}
// garment: offset of the torso and arms, clipped to hem, sleeve length, neckline and front opening
I float garment(V p,float off,float hem,float cuff,float gap0,float gapk){V q=v(fabsf(p.x),p.y,p.z);
 float t=smax(torso(p)-off,hem-p.y,.02f);
 float arm=smax(cap(q,v(.27f,.12f,.24f),v(.22f,-.62f,.46f),.17f,.135f,0)-off*.8f,cuff-p.y,.015f);
 float d=smin(t,arm,.06f);d=smax(d,p.y-.6f,.02f);
 if(gap0>0){float gw=gap0+gapk*(p.y-hem);float cut=fmaxf(q.x-gw,.05f-p.z);d=smax(d,-cut,.012f);}
 return d;}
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
I float local(int it,V p){ // p is in head or body cub space
 float d=9;V h=sub(p,HC);V ah=v(fabsf(h.x),h.y,h.z);
 switch(it){
 case SCARF:{part=0;return dScarf(p);}
 case CAP:{V q=sub(h,v(-.03f,.42f,.12f));q=rotz(q,.16f);q=rotx(q,-.16f);iq=q;
  float m=ell(q,v(.475f,.40f,.485f));m=smax(m,-(q.y+.01f),.02f);float k=atan2f(q.x,q.z)/(6.2832f/6);k=fabsf(k-roundf(k));m+=.010f*expf(-k*k*900)*ss(.02f,.1f,q.y);
  PICK(m,0)V b=sub(q,v(0,.015f,.42f));float by=b.y+.55f*b.x*b.x+.2f*b.z*b.z;float rr=hypotf(b.x/.40f,b.z/.44f);PICK(smax((rr-1)*.38f,fabsf(by)-.014f,.02f),1)
  PICK(ell(sub(q,v(0,.4f,0)),v(.05f,.028f,.05f)),2)return d*.85f;}
 case BOW:{V q=rotz(sub(h,v(-.40f,.53f,.50f)),.35f);iq=q;V a=v(fabsf(q.x),q.y,q.z);
  V l=sub(a,v(.155f,0,0));float wid=.045f+.6f*cl(a.x/.3f)*.17f;float m=ell(l,v(.165f,wid+.02f,.075f));m=smax(m,-ell(sub(l,v(.01f,0,.085f)),v(.085f,wid*.45f,.06f)),.025f);PICK(m,0)
  PICK(ell(q,v(.065f,.07f,.095f)),1)return d*.85f;}
 case HEADPHONES:{V q=h;iq=q;float R=(hypotf(q.x/.82f,q.y/.74f)-1)*.76f;PICK(smax(hypotf(R,(q.z-.08f)*.75f)-.045f,-q.y,.02f),0)
  V c=sub(ah,v(.80f,-.02f,.10f));iq=c;PICK(ell(c,v(.13f,.23f,.2f)),1)PICK(ell(sub(c,v(-.085f,0,0)),v(.09f,.26f,.23f)),2)PICK(ell(sub(c,v(.11f,0,0)),v(.05f,.12f,.11f)),3)return d*.85f;}
 case GLASSES:{V q=sub(ah,v(.30f,.02f,.79f));iq=q;float o=(powf(powf(fabsf(q.x)/.215f,2.6f)+powf(fabsf(q.y+.1f*q.x)/.165f,2.6f),1/2.6f)-1)*.165f;
  float z=q.z+.55f*q.x*q.x+.3f*q.y*q.y;PICK(smax(o,fabsf(z)-.012f,.006f),0)PICK(hypotf(fabsf(o),z)-.024f,1)
  PICK(cap(ah,v(.09f,.085f,.8f),v(0,.115f,.815f),.022f,.022f,0),1)PICK(cap(ah,v(.50f,.08f,.75f),v(.80f,.17f,.3f),.022f,.022f,0),1)PICK(cap(ah,v(.80f,.17f,.3f),v(.78f,.25f,0),.022f,.02f,0),1)return d*.85f;}
 case GRAD:{V q=rotz(sub(h,v(0,.55f,.08f)),.10f);q=rotx(q,-.14f);iq=q;PICK(smax(ell(q,v(.43f,.25f,.43f)),-q.y,.02f),0)
  V t=sub(q,v(0,.26f,0));float c=.766f,s=.643f;V b=v(c*t.x-s*t.z,t.y,s*t.x+c*t.z);PICK(box(b,v(.43f,.012f,.43f),.012f),1)
  PICK(ell(sub(t,v(0,.03f,0)),v(.06f,.03f,.06f)),2)PICK(cap(t,v(0,.032f,0),v(.36f,.032f,.33f),.014f,.014f,0),2)PICK(cap(t,v(.36f,.03f,.33f),v(.50f,-.22f,.40f),.016f,.016f,0),2)
  PICK(cap(t,v(.50f,-.22f,.40f),v(.53f,-.40f,.42f),.03f,.065f,0),3)return d*.85f;}
 case TOPHAT:{V q=rotz(sub(h,v(.06f,.56f,.06f)),.17f);q=rotx(q,-.12f);iq=q;float r=hypotf(q.x,q.z);
  PICK(smax(r-.47f-0*r,fabsf(q.y-.035f*ss(.3f,.47f,r)*2)-.022f,.02f),0)
  float rc=.285f+.035f*ss(.15f,.55f,q.y);PICK(smax(r-rc,fabsf(q.y-.23f)-.22f,.035f),1)return d*.85f;}
 case CROWN:{V q=rotz(sub(h,v(0,.555f,.08f)),.07f);q=rotx(q,-.12f);iq=q;float r=hypotf(q.x,q.z),az=atan2f(q.x,q.z);
  float k=az/(6.2832f/6);k=fabsf(k-roundf(k));float top=.15f+.19f*powf(cl(1-2*k),1.3f);float rr=.33f+.06f*cl(q.y/.3f);
  PICK(smax(fabsf(r-rr)-.022f,fmaxf(-q.y,q.y-top),.012f),0)
  PICK(hypotf(r-.335f,q.y-.012f)-.035f,0)
  float a6=roundf(az/(6.2832f/6))*(6.2832f/6);V tip=v(sinf(a6)*.39f,.355f,cosf(a6)*.39f);PICK(len(sub(q,tip))-.042f,0)
  float a7=(floorf(az/(6.2832f/6))+.5f)*(6.2832f/6);V g=v(sinf(a6)*.37f,.09f,cosf(a6)*.37f);PICK(len(sub(q,g))-.045f,1)V g2=v(sinf(a7)*.358f,.07f,cosf(a7)*.358f);PICK(len(sub(q,g2))-.03f,2)return d*.8f;}
 case MEDAL:case GOLDMEDAL:{V q=v(fabsf(p.x),p.y,p.z);iq=p;float big=it==GOLDMEDAL;
  float x0=.05f+(p.y+.02f)*.52f;float st=smax(fabsf(torso(p)-.115f)-.014f,fabsf(q.x-x0)-(big?.062f:.048f),.006f);st=smax(st,fmaxf(-.05f-p.y,p.y-.55f),.006f);st=smax(st,.05f-p.z,.006f);PICK(st,0)
  float R=big?.165f:.13f;V c=sub(p,v(0,-.06f-R,.635f));float r=hypotf(c.x,c.y);PICK(smax(r-R,fabsf(c.z)-.022f,.012f),1)PICK(hypotf(r-R+.014f,c.z-.022f)-.016f,1)
  PICK(hypotf(hypotf(c.x,c.y-R-.012f)-.035f,c.z)-.012f,1)return d*.85f;}
 case TEAMMEDAL:{V P=add(v(0,0,.65f),mul(sub(p,v(0,-.04f,.65f)),1/1.3f));P.y+=-.04f;P.z=p.z;p=P;iq=p;V c=sub(p,v(0,.055f,.62f));c.z+=.5f*c.y*c.y;PICK(box(c,v(.115f,.09f,.008f),.012f),0)PICK(box(sub(c,v(0,.1f,.005f)),v(.14f,.012f,.012f),.01f),1)
  V s=sub(p,v(0,-.19f,.65f));PICK(smax(star(s.x,s.y,.175f),fabsf(s.z)-.022f,.01f),1)PICK(len(v(s.x,s.y,(s.z-.015f)*2))-.06f,2)PICK(hypotf(hypotf(s.x,s.y-.17f)-.028f,s.z)-.011f,1)return d*1.f;}
 case RIBBON:{iq=p;V c=sub(p,v(0,-.08f,.64f));c.z+=.35f*c.y*c.y;V a=v(fabsf(c.x),c.y,c.z);
  float t1=fmaxf(fabsf(c.z-.008f*(c.x>0))-.012f,cap(v(c.x,c.y,0),v(-.075f,.07f,0),v(.115f,-.22f,0),.055f,.055f,0));
  float t2=fmaxf(fabsf(c.z+.012f)-.012f,cap(v(c.x,c.y,0),v(.075f,.07f,0),v(-.115f,-.22f,0),.055f,.055f,0));
  float lr=hypotf(a.x/1.0f,(a.y-.11f)/1.15f);float loop=fmaxf(fabsf(c.z)-.012f,fmaxf(fabsf(lr-.09f)-.05f,.07f-a.y));
  PICK(t1,0)PICK(t2,0)PICK(loop,0)return d*.85f;}
 case SHIRT:{iq=p;PICK(garment(p,.075f,-.42f,-.14f,0,0),0)
  PICK(hypotf(hypotf(p.x/1.1f,(p.z-.12f))-.37f,p.y-.40f-.14f*(.3f-p.z))-.035f,1)return d*.85f;}
 case VEST:{iq=p;PICK(garment(p,.082f,-.42f,9,.035f,.16f),0)return d*.85f;}
 case JACKET:{iq=p;PICK(garment(p,.09f,-.45f,-.46f,.018f,.04f),0)
  V q=v(fabsf(p.x),p.y,p.z);V c=rotz(sub(q,v(.17f,.27f,.60f)),-.65f);PICK(box(c,v(.055f,.14f,.012f),.022f),1)return d*.85f;}
 case KIMONO:{iq=p;V q=v(fabsf(p.x),p.y,p.z);float g=garment(p,.078f,-.48f,-.3f,0,0);float vn=fmaxf(q.x-(p.y+.14f)*.55f,.05f-p.z);g=smax(g,-vn,.012f);PICK(g,0)
  float belt=smax(torso(p)-.112f,fabsf(p.y+.22f)-.055f,.012f);PICK(belt,1)V k=sub(p,v(.02f,-.23f,.60f));PICK(ell(k,v(.085f,.075f,.055f)),1)
  for(int s=-1;s<=1;s+=2){V e=rotz(sub(k,v(s*.075f,-.14f,.02f)),s*.36f);PICK(box(e,v(.04f,.13f,.012f),.014f),1)}return d*.85f;}
 case LABCOAT:{iq=p;float g=garment(p,.092f,-.58f,-.47f,.075f,.2f);PICK(g,0)
  V q=v(fabsf(p.x),p.y,p.z);V c=rotz(sub(q,v(.24f,.22f,.61f)),-.55f);PICK(box(c,v(.052f,.17f,.01f),.02f),1)return d*.85f;}
 case HALO:{V q=sub(h,v(0,.93f,0));iq=q;q=rotx(q,.45f);PICK(hypotf(hypotf(q.x,q.z)-.44f,q.y)-.036f,0)return d*.9f;}
 case EGG:case CRACKED:{V q=sub(p,v(.1f,-.03f,0));iq=q;float w=1-.16f*q.y;PICK(ell(v(q.x/w,q.y,q.z/w),v(.66f,.84f,.66f))*.85f,0)return d;}
 case APPLE:{V q=sub(p,v(.1f,.52f,0));iq=q;float r=hypotf(q.x,q.z);float body=ell(sub(v(fabsf(q.x),q.y,q.z),v(.07f,0,0)),v(.33f,.37f,.34f));body=smax(body,-(len(sub(q,v(0,.43f,0)))-.13f),.08f);PICK(body,0)
  PICK(cap(q,v(0,.27f,0),v(.05f,.46f,0),.028f,.022f,0),1)V l=rotz(sub(q,v(.17f,.42f,.02f)),.45f);PICK(ell(l,v(.14f,.065f,.025f)),2)return d*.85f;}
 case BANANA:{V q=rotz(sub(p,v(.1f,.55f,0)),-.25f);iq=q;float R=.55f;V c=sub(q,v(0,.42f,0));float a=atan2f(c.x,-c.y);float a2=fminf(.95f,fmaxf(-.95f,a));V on=v(sinf(a2)*R,-cosf(a2)*R,0);float t=a2/.95f;float rad=.14f*(1-.55f*t*t*t*t);
  PICK(len(sub(c,on))-rad,0)PICK(cap(c,v(sinf(-.95f)*R,-cosf(-.95f)*R,0),v(sinf(-1.15f)*R,-cosf(-1.15f)*R,0),.05f,.035f,0),1)return d*.85f;}
 case CARROT:{V q=rotz(sub(p,v(.1f,.52f,0)),-.75f);iq=q;PICK(cap(q,v(-.40f,0,0),v(.20f,0,0),.03f,.155f,0),0)
  for(int k=-1;k<=1;k++){PICK(cap(q,v(.26f,0,0),v(.50f,.13f*k,.03f*k),.028f,.05f,0),2)}return d*.85f;}
 case FISH:{V q=rotz(sub(p,v(.1f,.55f,0)),.22f);iq=q;PICK(ell(sub(q,v(-.07f,0,0)),v(.37f,.22f,.13f)),0)
  V t=sub(q,v(.36f,0,0));float tail=fmaxf(fmaxf(fabsf(t.y)-(.04f+(t.x+.08f)*.95f),fabsf(t.x-.03f)-.12f),fabsf(t.z)-.02f);PICK(tail-.012f,1)
  PICK(ell(sub(q,v(-.06f,.21f,0)),v(.15f,.07f,.02f)),1)PICK(len(sub(q,v(-.28f,.04f,.10f)))-.052f,2)return d*.8f;}
 case BREAD:{V q=rotz(sub(p,v(.1f,.55f,0)),.12f);q=rotx(q,.3f);iq=q;float loaf=smin(box(sub(q,v(0,-.08f,0)),v(.30f,.09f,.16f),.08f),ell(sub(q,v(0,.04f,0)),v(.44f,.24f,.25f)),.06f);PICK(smax(loaf,-(q.y+.24f),.04f),0)return d*.85f;}
 case COOKIE:{V q=sub(p,v(.1f,.55f,0));q=rotx(q,-.35f);iq=q;float r=hypotf(q.x,q.y)+.012f*sinf(atan2f(q.x,q.y)*7);float dd=smax(r-.37f,fabsf(q.z)-.07f,.06f);dd-=.012f*noise(mul(q,14));PICK(dd,0)
  const float ch[7][2]={{-.18f,.13f},{.09f,.20f},{.20f,-.02f},{-.04f,.0f},{-.22f,-.11f},{.02f,-.21f},{.19f,-.19f}};for(int k=0;k<7;k++){PICK(ell(sub(q,v(ch[k][0],ch[k][1],.075f)),v(.055f,.048f,.035f)),1)}return d*.85f;}
 }
 return d;}
I float dItem(V p){int it=curItem;
 if(it==EGG||it==CRACKED||isFood(it))return local(it,p);
 if(it==HALO)return local(it,hq(p))*G.head;
 if(onHead(it))return local(it,hq(p))*G.head;
 V q=bq(p);V c=sub(q,v(0,-.05f,.2f));float bb=len(c)-1.f;if(bb>.3f)return bb;return local(it,q);}
