// Straenge fuer dungeon9*.cpp; P2{x,y} muss bekannt sein
#pragma once
// geschwungener Strang: geglaetteter Linienzug mit laufendem Radius
struct Strang{std::vector<P2>p;std::vector<float>r,s;float z,x0,x1,y0,y1;};
static Strang strang(const std::vector<V>&K,float z,bool spiegel=false,float mitte=0){Strang S;S.z=z;int n=(int)K.size();float L=0;
  auto k=[&](int i){V q=K[std::min(n-1,std::max(0,i))];if(spiegel)q.x=2*mitte-q.x;return q;};
  for(int i=0;i<n-1;i++)for(int j=0;j<=(i==n-2?20:19);j++){float t=j/20.f,a=t*t,b=a*t;V A=k(i-1),B=k(i),C=k(i+1),D=k(i+2);auto c=[&](float p,float q,float r,float s){return .5f*(2*q+(r-p)*t+(2*p-5*q+4*r-s)*a+(3*q-p-3*r+s)*b);};
    P2 P{c(A.x,B.x,C.x,D.x),c(A.y,B.y,C.y,D.y)};if(S.p.size())L+=hypotf(P.x-S.p.back().x,P.y-S.p.back().y);S.p.push_back(P);S.r.push_back(std::max(.05f,c(A.z,B.z,C.z,D.z)));S.s.push_back(L);}
  S.x0=S.y0=1e9;S.x1=S.y1=-1e9;for(size_t i=0;i<S.p.size();i++){S.x0=std::min(S.x0,S.p[i].x-S.r[i]);S.x1=std::max(S.x1,S.p[i].x+S.r[i]);S.y0=std::min(S.y0,S.p[i].y-S.r[i]);S.y1=std::max(S.y1,S.p[i].y+S.r[i]);}return S;}
struct Tref{float q,s,r;}; // q = -1..1 quer, s = Laenge, r = Radius; |q| > 1 = daneben
static Tref treffer(const Strang&S,float x,float y){Tref T{9,0,1};if(x<S.x0||x>S.x1||y<S.y0||y>S.y1)return T;for(size_t i=0;i+1<S.p.size();i++){P2 a=S.p[i],b=S.p[i+1];float dx=b.x-a.x,dy=b.y-a.y,l=dx*dx+dy*dy+1e-9f,t=cl(((x-a.x)*dx+(y-a.y)*dy)/l,0,1),ex=x-a.x-t*dx,ey=y-a.y-t*dy,r=mixf(S.r[i],S.r[i+1],t),d=hypotf(ex,ey)/r;if(d<fabsf(T.q)){T.q=(ex*dy-ey*dx)<0?-d:d;T.s=mixf(S.s[i],S.s[i+1],t);T.r=r;}}return T;}
static float rund(const Tref&T,float k=1){return T.r*k*sqrtf(std::max(0.f,1-T.q*T.q));}
