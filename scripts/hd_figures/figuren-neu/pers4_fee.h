// Fee aus pers3b.cpp mit freier Stabhaltung
#pragma once
static Tr feeS(V p,float fl,V wa,V wb){Tr t{1e9f,0};V k=ry(rz(p-V{-2.0f,3.1f,1.0f},-.12f),.62f);
  float sk=smin(ell(k-V{0,0,0},{2.75f,2.6f,2.6f}),ell(k-V{0,-.9f,.4f},{2.2f,1.8f,2.1f}),.6f);{V e=k;e.x=fabsf(e.x);sk=smin(sk,kegel(e,{2.3f,-.4f,-.1f},{4.1f,.3f,-.6f},.6f,.1f),.3f);}u(t,sk,F_HAUT);
  float h=ell(k-V{0,.35f,-.45f},{3.1f,3.0f,2.95f});h=std::max(h,k.z-.9f-std::max(0.f,k.y-.7f)*2.2f);{Straehne S[]={{{.3f,2.4f,1.7f},{-1.2f,1.7f,2.7f},{-2.5f,-.2f,2.0f},.62f},{{.3f,2.4f,1.7f},{1.3f,1.6f,2.6f},{2.6f,0,1.8f},.62f},{{.2f,2.5f,1.8f},{.2f,1.8f,2.8f},{-.6f,.7f,2.9f},.5f}};for(auto&a:S)h=smin(h,str(k,a),.1f);}
  {Straehne S[]={{{0,5.6f,.0f},{2.2f,4.7f,-.4f},{4.4f,3.0f,-.6f},1.15f},{{.2f,4.0f,-.4f},{2.6f,3.2f,-.6f},{4.6f,1.3f,-.6f},1.15f},{{-1.6f,5.2f,.4f},{.2f,6.1f,-.3f},{2.6f,5.8f,-.9f},.95f}};for(auto&a:S)h=smin(h,str(p,a),.25f);}u(t,h,F_HAAR);
  // Leib schraeg nach rechts unten
  V a{-.7f,.6f,.3f},b{1.2f,-2.2f,.1f};u(t,kegel(p,a,b,1.15f,.95f),F_KLEID);V d=norm(b-a);V q=p-b;float al=dot(q,d);float rr=len(q-d*al);float w=atan2f(dot(q,V{d.y,-d.x,0}),q.z);float ro=std::max((rr-(.95f+.52f*al)-.2f*sinf(w*7)*ss(0,1.5f,al))*.75f,std::max(-al-.2f,al-2.5f-.35f*fabsf(sinf(w*3.5f))));u(t,ro,F_KLEID);u(t,std::max(fabsf(dot(p-b,d)+.1f)-.32f,rr-1.2f),F_BAND);
  // Beine
  V c=b+d*1.6f;u(t,smin(kegel(p,c+V{-.3f,0,.4f},{1.9f,-5.2f,.9f},.72f,.52f),kegel(p,{1.9f,-5.2f,.9f},{3.0f,-6.6f,.4f},.52f,.4f),.2f),F_HAUT);u(t,smin(kegel(p,c+V{.4f,.1f,-.3f},{3.7f,-4.2f,-.3f},.72f,.52f),kegel(p,{3.7f,-4.2f,-.3f},{5.2f,-4.9f,-.6f},.52f,.36f),.2f),F_HAUT);
  u(t,kegel(p,{2.55f,-6.0f,.6f},{3.4f,-7.0f,.3f},.56f,.3f),F_SCHUH);u(t,kegel(p,{4.6f,-4.65f,-.5f},{5.7f,-5.1f,-.7f},.56f,.3f),F_SCHUH);
  // Arme, Zauberstab
  u(t,smin(kegel(p,{-1.5f,.3f,1.0f},{-3.1f,-1.2f,1.7f},.58f,.5f),kegel(p,{-3.1f,-1.2f,1.7f},{-5.0f,-1.7f,2.0f},.5f,.5f),.2f),F_HAUT);u(t,smin(kegel(p,{.4f,.6f,.7f},{2.3f,-.3f,1.6f},.58f,.5f),kegel(p,{2.3f,-.3f,1.6f},{4.2f,-1.0f,1.7f},.5f,.45f),.2f),F_HAUT);
  u(t,kegel(p,wa,wb,.24f,.2f),F_STAB);{V e=p-wb-norm(wb-wa)*.6f;float r=sqrtf(e.x*e.x+e.y*e.y),an=atan2f(e.y,e.x);u(t,std::max((r-(.78f+.36f*cosf(5*(an-1.57f))))*.6f,fabsf(e.z)-.3f),F_STAB);}
  // Fluegel
  for(int i=0;i<2;i++){V e=p-V{1.0f,1.0f,-1.2f-i*.7f};float w1=fl>0?.98f-.42f*i:-.05f-.40f*i+.35f;V o=rz(e,-w1);float lg=i?2.2f:2.9f;float f=ell(o-V{lg+.4f,0,0},{lg,i?1.35f:1.75f,.38f});u(t,smin(f,kegel(o,{0,0,0},{lg*1.7f,.6f,0},.3f,.3f),.4f)*.8f,F_FLUEG);
    if(!i){V o2=rz(e,-(w1-.62f));u(t,ell(o2-V{2.7f,0,-.3f},{2.1f,1.1f,.34f})*.8f,F_FLUEG);}}
  return t;}
