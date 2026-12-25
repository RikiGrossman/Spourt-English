// Materials: cloth, satin, metal and glass, all in linear light.
static V itemShade(V p,V n,V vd,V li,float nh,float a,float sh){
 int it=curItem;V u=(it==EGG||it==CRACKED||isFood(it))?p:(onHead(it)||it==HALO)?hq(p):bq(p);
 local(it,u);int m=part;V q=iq;
 V col=v(.5f,.5f,.5f);float gl=.03f,ex=12,metal=0,glass=0;
 float weave=.9f+.1f*sinf((q.x+q.y)*330)*sinf((q.x-q.y)*330),grain=.9f+.2f*noise(mul(u,60));
 V red=v(.70f,.045f,.05f),white=v(.80f,.78f,.72f),gold=v(.95f,.62f,.13f),dark=v(.018f,.017f,.02f),navy=v(.04f,.09f,.30f);
 switch(it){
 case SCARF:{dScarf(u);col=((int)floorf(sv/7.f)&1)?v(.86f,.80f,.68f):v(.62f,.035f,.05f);col=mul(col,.8f+.4f*noise(mul(u,90)));weave=1;gl=0;}break;
 case CAP:{col=v(.045f,.16f,.50f);if(m==1)col=q.z>0&&n.y<-.2f?v(.03f,.1f,.32f):red;if(m==2)col=red;
  float kk=atan2f(q.x,q.z)/(6.2832f/6);kk=fabsf(kk-roundf(kk));
  if(m==0){float st=(1-ss(.004f,.009f,fabsf(kk-.045f)))*ss(-.2f,.2f,sinf(q.y*150));col=mix(col,v(.5f,.62f,.85f),.7f*st);
   if(q.z>.2f){float bx=q.x,by=q.y-.17f,R0=hypotf(bx,by);if(R0<.115f)col=white;if(R0>.103f&&R0<.115f)col=red;float lx=fabsf(bx),px=lx-.036f,py=by-.022f;float e1=hypotf((.82f*px+.57f*py)/.042f,(-.57f*px+.82f*py)/.021f);if(e1<1||(lx<.007f&&by<.012f&&by>-.065f))col=v(.06f,.40f,.09f);}}
  else if(m==1){float rr=hypotf(q.x/.40f,(q.z-.42f)/.44f);for(int j=0;j<4;j++)if(fabsf(rr-(.92f-.09f*j))<.007f&&sinf(atan2f(q.x,q.z-.3f)*110)>-.3f)col=mix(col,v(.95f,.6f,.55f),.55f);}
  gl=.035f;}break;
 case BOW:{col=m?v(.62f,.035f,.16f):v(.86f,.08f,.24f);if(!m&&fabsf(fabsf(q.y)-.02f-.3f*fabsf(q.x)*.3f)<.008f)col=v(.95f,.45f,.55f);gl=.22f;ex=18;weave=.96f+.04f*sinf(q.x*500);}break;
 case HEADPHONES:{col=m==0?v(.05f,.05f,.06f):m==1?v(.03f,.42f,.45f):m==2?dark:v(.75f,.76f,.8f);gl=m==2?.04f:.35f;ex=30;weave=m==2?grain:1;metal=m==3;}break;
 case GLASSES:{if(m==0){col=v(.012f,.015f,.022f);glass=1;gl=.9f;ex=80;}else{col=v(.02f,.018f,.018f);gl=.5f;ex=40;}weave=1;}break;
 case GRAD:{col=m<2?v(.025f,.025f,.035f):gold;gl=m<2?.03f:.3f;weave=m==3?.6f+.4f*fabsf(sinf(atan2f(q.z-.4f,q.x-.52f)*14)):weave;}break;
 case TOPHAT:{col=v(.02f,.018f,.022f);if(m==1&&q.y>.035f&&q.y<.14f)col=red;gl=.14f;ex=20;weave=.94f+.06f*grain;}break;
 case CROWN:{col=m==0?gold:m==1?v(.65f,.01f,.05f):v(.02f,.12f,.55f);metal=m==0;gl=m?.9f:.6f;ex=m?70:35;weave=1;}break;
 case MEDAL:case GOLDMEDAL:{float big=it==GOLDMEDAL;weave=.93f+.07f*sinf(u.y*600);
  if(m==0){float x0=fabsf(u.x)-.05f-(u.y+.02f)*.52f;if(big){col=red;if(fabsf(x0)<.014f)col=white;}else{col=v(.04f,.18f,.55f);if(fabsf(x0)<.016f)col=white;}gl=.1f;}
  else{col=gold;metal=1;gl=.5f;ex=30;weave=1;float R=big?.165f:.13f;V c=sub(u,v(0,-.06f-R,.635f));float r=hypotf(c.x,c.y);
   if(fabsf(r-R*.68f)<.008f)col=mul(gold,.45f);
   if(big){float one=fminf(fmaxf(fabsf(c.x-.004f)-.019f,fabsf(c.y)-.072f),cap(v(c.x,c.y,0),v(-.038f,.035f,0),v(0,.068f,0),.013f,.013f,0));one=fminf(one,fmaxf(fabsf(c.x)-.045f,fabsf(c.y+.068f)-.012f));if(one<0)col=mul(gold,.3f);}
   else if(star(c.x,c.y,.072f)<0)col=mul(gold,.38f);}}break;
 case TEAMMEDAL:{V P=mul(sub(u,v(0,-.04f,.65f)),1/1.3f);u=add(v(0,-.04f,.65f),P);u.y=P.y-.04f;u.z=iq.z;if(m==0){float k=fabsf(u.x);col=k<.022f?white:k<.062f?red:navy;weave=.9f+.1f*sinf(u.x*600);gl=.08f;}else{col=m==2?v(.03f,.25f,.12f):v(.80f,.45f,.14f);metal=1;gl=.55f;ex=28;weave=1;}}break;
 case RIBBON:{col=v(.25f,.07f,.50f);float k=fabsf(sinf((u.x+u.y*.6f)*90));if(k>.93f)col=v(.55f,.35f,.8f);gl=.3f;ex=16;weave=1;}break;
 case SHIRT:{col=m?v(.015f,.16f,.30f):v(.03f,.36f,.62f);if(!m){if(u.z>0&&star(u.x,u.y+.04f,.13f)<0)col=v(.95f,.68f,.08f);if(fabsf(u.y+.37f)<.007f||fabsf(u.y+.095f)<.007f&&fabsf(u.x)>.2f)col=mul(col,.6f);}}break;
 case VEST:{col=v(.95f,.30f,.015f);float x=fabsf(u.x),gw=.035f+.16f*(u.y+.42f);if(fabsf(u.y+.24f)<.05f||fabsf(x-.27f)<.035f&&u.y>-.24f){col=v(.55f,.60f,.62f);gl=.4f;ex=8;if(fabsf(u.y+.24f)<.012f)col=v(.95f,.75f,.05f);}if(x<gw+.028f&&u.z>.1f)col=v(.95f,.75f,.05f);}break;
 case JACKET:{col=m?v(.14f,.05f,.018f):v(.26f,.095f,.03f);weave=.8f+.4f*noise(mul(u,45))*.7f+.15f*noise(mul(u,110));gl=.13f;ex=14;
  float x=fabsf(u.x);if(!m){if(x<.055f&&x>.03f&&u.z>.1f){col=sinf(u.y*260)>0?v(.7f,.66f,.5f):v(.2f,.18f,.13f);gl=.4f;}if(u.y<-.37f||u.y<-.4f){col=mul(col,.45f);weave*=.85f+.25f*sinf(atan2f(u.x,u.z)*90);}
   if(u.z>.2f&&fabsf(u.y+.2f+(x-.3f)*.5f)<.008f&&x>.22f&&x<.4f)col=mul(col,.4f);if(fabsf(x-.2f-u.y*.1f)<.004f&&u.y>-.37f&&sinf(u.y*170)>0)col=v(.55f,.35f,.16f);}}break;
 case KIMONO:{if(m==0){col=white;float x=fabsf(u.x),e=x-(u.y+.14f)*.55f;if(u.z>.1f&&u.y>-.2f&&e<.06f)col=mul(white,fabsf(e-.045f)<.006f?.55f:.9f);weave=.86f+.14f*sinf(u.x*220)*sinf(u.y*220);if(u.z>0&&u.y<-.28f&&fabsf(u.x+.02f)<.008f)col=mul(white,.55f);}
  else{col=v(.022f,.02f,.022f);gl=.08f;if(u.y<-.42f&&fabsf(u.y+.45f)<.014f)col=gold;weave=.85f+.15f*sinf((u.y+u.x*.3f)*420);}}break;
 case LABCOAT:{col=m?v(.70f,.72f,.76f):v(.83f,.85f,.87f);if(!m){float x=fabsf(u.x),gw=.075f+.2f*(u.y+.58f);if(x<gw+.022f&&u.z>.1f)col=v(.55f,.58f,.64f);
   for(int j=0;j<3;j++)if(u.z>.2f&&hypotf(u.x-(.075f+.2f*(.24f-.13f*j)+.065f),u.y-(-.14f-.11f*j))<.024f)col=v(.05f,.09f,.18f);
   if(u.z>.2f&&u.x>.24f&&u.x<.40f&&u.y<-.03f&&u.y>-.19f&&(u.y>-.045f||fabsf(u.x-.25f)<.008f||fabsf(u.x-.39f)<.008f||u.y<-.178f))col=v(.45f,.48f,.55f);
   if(u.z>.2f&&fabsf(u.x-.29f)<.014f&&u.y>-.05f&&u.y<.07f)col=v(.02f,.12f,.55f);if(u.z>.2f&&fabsf(u.x-.34f)<.014f&&u.y>-.05f&&u.y<.045f)col=red;}}break;
 case HALO:{V g=mul(v(1.5f,.95f,.22f),.8f+.5f*cl(n.y)+1.2f*powf(nh,8));return g;}
 case EGG:case CRACKED:{col=v(.82f,.70f,.50f);float nn=noise(mul(u,5))-.5f,x=fabsf(q.x);
  float st=ss(.45f,.72f,sinf(q.y*15+nn*4+x*3))*ss(.2f,.4f,x+nn*.25f);st=fmaxf(st,ss(.55f,.8f,sinf(atan2f(q.x,q.z)*7+nn*3))*ss(.42f,.62f,q.y+nn*.2f));
  col=mix(col,v(.72f,.22f,.03f),ss(.05f,.4f,noise(mul(u,2.3f))-.3f)+.2f*ss(-.1f,-.6f,q.y));col=mix(col,v(.07f,.035f,.02f),st);if(noise(mul(u,34))>.74f)col=mul(col,.6f);
  if(it==CRACKED){float z=atan2f(q.x,q.z)*5;float tri=fabsf(z-floorf(z)-.5f)*2;float line=q.y-.2f-.13f*tri-.07f*(noise(mul(u,6))-.5f);float t=fabsf(line);
   float br=fabsf(q.x-.12f-.1f*fabsf(q.y*6-floorf(q.y*6)-.5f));if(t<.026f||(br<.014f&&line<0&&line>-.22f&&q.z>0))col=v(.02f,.008f,.004f);else if(line>0&&t<.05f)col=white;}
  weave=.95f+.08f*noise(mul(u,90));gl=.12f;ex=14;}break;
 case APPLE:{col=m==1?v(.12f,.06f,.02f):m==2?v(.06f,.35f,.05f):mix(v(.62f,.012f,.02f),v(.85f,.45f,.05f),ss(.45f,.85f,noise(mul(q,5)))*ss(-.2f,.25f,q.y));if(!m&&noise(mul(q,45))>.76f)col=add(col,v(.12f,.08f,.02f));gl=m?.1f:.5f;ex=40;weave=1;}break;
 case BANANA:{col=m?v(.10f,.06f,.015f):v(.95f,.66f,.04f);if(!m){if(noise(mul(q,28))>.80f)col=v(.25f,.12f,.02f);if(fabsf(q.z-.09f)<.008f||fabsf(q.z+.02f)<.004f)col=mul(col,.8f);}gl=.18f;ex=20;weave=1;}break;
 case CARROT:{col=m==2?v(.07f,.36f,.05f):v(.90f,.24f,.015f);if(!m&&sinf(q.x*48+noise(mul(q,9))*5)>.93f)col=mul(col,.6f);gl=.1f;weave=1;}break;
 case FISH:{if(m==2){float r=hypotf(q.x+.285f,q.y-.045f);col=r<.026f?dark:white;gl=.8f;ex=60;}else{col=m?v(.04f,.17f,.34f):mix(v(.62f,.68f,.74f),v(.05f,.22f,.42f),ss(-.02f,.14f,q.y));float sc=fabsf(sinf(q.x*55+sinf(q.y*55)*1.6f));if(!m&&q.x>-.18f&&sc>.92f)col=mul(col,.72f);if(!m&&fabsf(q.x+.19f+q.y*q.y*1.6f)<.009f)col=mul(col,.45f);if(m&&sinf(q.y*110)>.6f)col=mul(col,1.6f);gl=.5f;ex=30;}weave=1;}break;
 case BREAD:{float nn=noise(mul(q,11));col=mix(v(.55f,.25f,.055f),v(.34f,.12f,.025f),ss(.0f,.22f,q.y)*nn*1.4f);if(q.y<-.13f)col=v(.72f,.48f,.19f);for(int k=-1;k<=1;k++){float t=fabsf(q.x-.19f*k-q.z*.7f);if(t<.028f&&q.y>.08f)col=v(.82f,.60f,.28f);}gl=.07f;weave=.9f+.2f*noise(mul(q,55));}break;
 case COOKIE:{col=m?v(.09f,.035f,.012f):mix(v(.66f,.36f,.10f),v(.42f,.18f,.04f),ss(.25f,.37f,hypotf(q.x,q.y)));gl=m?.2f:.04f;ex=20;weave=m?1:.82f+.36f*noise(mul(q,34));}break;
 }
 col=mul(col,weave);V c;
 V R=sub(vd,mul(n,2*dot(vd,n)));
 if(metal){V e=env(R);float l=.35f+.65f*cl((dot(n,KL)+.4f)/1.4f)*(.4f+.6f*sh);c=add(mul(col,l*.85f*(.5f+.5f*a)),mul(had(col,e),.75f));c=add(c,mul(v(1,.95f,.8f),gl*powf(nh,ex)*sh));}
 else{c=had(col,li);c=mul(c,.5f+.5f*a);c=add(c,mul(v(1,1,1),gl*powf(nh,ex)*sh));
  if(glass){float F=.06f+.5f*powf(1-cl(-dot(vd,n)),5);c=add(c,mul(env(R),F));c=add(c,mul(v(.05f,.1f,.2f),ss(-.02f,-.12f,q.y)));float g=q.x+q.y*.9f;c=add(c,mul(v(1,1,1),.18f*(1-ss(.012f,.022f,fabsf(g+.05f)))+.09f*(1-ss(.006f,.012f,fabsf(g-.01f)))));}}
 return c;}
