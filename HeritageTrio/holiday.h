#pragma once
#include <stdint.h>
#include <stddef.h>
#include <math.h>

// Keep the first 28 bytes compatible with the original seven-pattern settings.
// The clock, not a start packet, determines the frame at every window.
struct Holiday {
  uint32_t colors[3]={0xff0000,0x00dc00,0xff9800};
  int fx=1, tempo=1200, span=3, offset=500;
  int row=1;                         // basement 0, first 1, upstairs 2, attic 3
  uint8_t acts[4]={16,11,6,14};
  static constexpr int SHOW=20;
  bool valid() const {
    for(auto a:acts)if(a>=SHOW)return false;
    for(auto c:colors)if(c>0xffffffu)return false;
    return fx>=0 && fx<=SHOW && tempo>=800 && tempo<=6000 &&
           span>=1 && span<=3 && offset>=0 && offset<=1000 && row>=0 && row<=3;
  }
  static float ease(float v) {
    v=fminf(1.f,fmaxf(0.f,v));
    return v*v*(3.f-2.f*v);
  }
  static float spot(float d,float width){return 1.f-ease(fabsf(d)/width);}
  static float wave(float v){return .5f+.5f*cosf(v*6.28318530718f);}
  static uint32_t seedFor(uint32_t tick,int x,int lane) {
    uint32_t seed=tick*2654435761u + x*7919u + lane*1033u;
    seed^=seed>>16;seed*=0x7feb352du;seed^=seed>>15;
    return seed;
  }
  // lane runs 0..2 from street left to right. x includes each flame's position.
  void render(int effect,uint64_t t,int lane,float* rgb) const {
    if(effect==5)t+=uint64_t(tempo)*6 - uint64_t(tempo)*offset*2/1000 - uint64_t(tempo)*lane/6;
    const uint64_t tick=t/tempo;
    const float p=float(t%tempo)/tempo;
    const float x=.00094f*offset+.03f*lane;
    const float z=(float(tick%6)+p)/6.f;
    const float q=(float(tick%3)+p)/3.f;
    int a=int(tick%span);
    float mix=0,light=1;
    switch(effect){
      case 0: a=lane%span;break;                         // Steady trio
      case 1: light=p<.64f?1.f:0.f;break;                // Blink together
      case 2: break;                                     // Change together
      case 3: mix=ease(p);break;                         // Fade together
      case 4: a=(a+span-lane%span)%span;                 // Trio chase
              light=tick%3==uint64_t(lane)?1.f:.18f;break;
      case 5: mix=ease(p);light=.24f+.76f*sinf(p*3.14159265f);break;
      case 6: {
        uint32_t seed=seedFor(uint32_t(tick),offset,lane);
        a=(lane+seed%span)%span;
        light=.22f+.78f*powf(sinf(p*3.14159265f),float(2+(seed%5)));
        break;
      }
      case 7: {                                         // Breathing glow
        float v=(float(tick%2)+p)*.5f;
        a=int((tick/2)%span);light=.12f+.88f*wave(v-.5f);mix=ease(5.f*v-4.f);break;
      }
      case 8: {                                         // Pendulum
        float pos=1.f-cosf(6.28318530718f*q);
        a=lane%span;light=.09f+.91f*spot(pos-lane,1.16f);break;
      }
      case 9: {                                         // Center bloom
        float v=(float(tick%2)+p)*.5f;
        a=int((tick/2)%span);light=.07f+.93f*spot(v-(lane==1?.29f:.61f),.39f);break;
      }
      case 10: {                                        // Comet
        float d=q*1.56f-.14f-x;
        a=int((tick/3)%span);mix=ease(d*3.f);
        light=.045f+.955f*spot(d,d<0?.16f:.45f);break;
      }
      case 11: {                                        // Mirror ripple
        float d=2.f*fabsf(x-.5f);
        a=int((tick/3)%span);mix=ease(d);
        light=.09f+.91f*spot(1.7f*q-.32f-d,.39f);break;
      }
      case 12: {                                        // Floor duet
        float v=(float(tick%2)+p)*.5f;
        a=(row+1)%span;light=.13f+.87f*wave(v+(row%2)*.5f);break;
      }
      case 13: {                                        // Snowfall
        float delay=(seedFor(1,offset,lane)%1000)*.00052f;
        float v=1.66f*q-.15f-delay;
        a=lane%span;light=.055f+.945f*spot(v-(3-row)*.26f,.245f);break;
      }
      case 14: {                                        // Fireworks
        int burst=int((tick/3)%3);
        float dx=fabsf(x-(burst==0?.28f:burst==1?.72f:.5f));
        float launch=spot(dx,.19f)*spot(q-(.07f+.135f*row),.12f);
        float age=q-.32f-.49f*dx-.055f*fabsf(float(row-2));
        float spark=spot(age-.106f,.205f);
        float shimmer=.60f+.40f*wave(age*3.f+.23f*lane+1.4f*x);
        a=(burst+lane)%span;mix=ease(age*4.f);
        light=.04f+.96f*fmaxf(launch,spark*shimmer);break;
      }
      case 15: {                                        // Aurora
        float v=(z+1.f-.70f*x+.12f*row)*span;
        a=int(v)%span;mix=ease(v-floorf(v));
        light=.35f+.65f*wave(2.f*z+1.3f*x-.18f*row);break;
      }
      case 16: {                                        // Marquee
        int group=int(offset*.005f+.5f)+lane;
        a=group%span;light=.14f+.86f*wave(q-group/3.f);break;
      }
      case 17: {                                        // Fireflies
        uint32_t seed=seedFor(7,offset,lane);
        float v=z+(seed%1000)*.001f;
        a=(seed>>12)%span;
        light=.035f+.965f*powf(wave(v),6.f)*(.6f+.4f*wave(3.f*v));break;
      }
      case 18: {                                        // Heartbeat
        float v=(float(tick%2)+p)*.5f;
        a=int((tick/2)%span);
        light=.12f+.88f*fmaxf(spot(v-.20f,.18f),.73f*spot(v-.51f,.17f));break;
      }
      case 19: {                                        // Color wash
        a=int((tick/2)%span);
        mix=ease(((float(tick%2)+p)*.5f-.62f*x)/.38f);
        // A single selected color uses a moving brightness edge instead.
        if(span==1)light=.23f+.77f*((tick/2)%2?1.f-mix:mix);
        break;
      }
    }
    uint32_t c=colors[a],d=colors[(a+1)%span];
    for(int k=0;k<3;k++){
      int shift=16-8*k;
      float u=(c>>shift)&255,v=(d>>shift)&255;
      rgb[k]=(u+(v-u)*mix)*light;
    }
  }
  void sample(uint64_t timeMs,int lane,float* rgb) const {
    if(fx!=SHOW){render(fx,timeMs,lane,rgb);return;}
    // The same four six-step acts repeat on each board. During the last
    // half-step, blend into the first frame of the next act, including wrap.
    const uint32_t duration=6u*tempo;
    const int part=int((timeMs/duration)%4);
    const uint32_t here=timeMs%duration;
    render(acts[part],here,lane,rgb);
    const uint32_t fade=tempo/2;
    if(here>=duration-fade){
      float next[3];render(acts[(part+1)%4],0,lane,next);
      float f=ease(float(here-(duration-fade))/fade);
      for(int k=0;k<3;k++)rgb[k]+=(next[k]-rgb[k])*f;
    }
  }
};
static_assert(offsetof(Holiday,row)==28,"Original holiday settings layout changed");
