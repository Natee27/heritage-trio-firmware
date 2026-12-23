// Heritage Trio | ESP32-C3 SuperMini | Arduino-ESP32 3.3.4
// GPIO4 -> center -> left -> right, three GRB WS2812B. No extra libraries.
// Setup over native USB CDC. No Wi-Fi password or other secret in the build.
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <esp32-hal-rmt.h>
#include <time.h>
#include "Site.h"
#include "sunset.h"
#include "holiday.h"
#include <sys/time.h>
#include "page.h"
constexpr int DATA_OUT=4, KEY=9;
constexpr int PIXELS=3;

Preferences pref;
WebServer http(80);
String host,ssid,pass,admin,serialLine;
Holiday holiday;
int offAt=1380,scene=0,brightness=24,minuteNow=-1,sunset=-1,day=-1,prevWindow=-1;
bool autoOn=false,lit=true,started=false,testing=false,custom=false,rmtOK=false;
uint32_t testStart,goodFrames=0;
uint32_t dimAt=0;
bool dimPending=false;
int flickerPct=50;
bool flickerPending=false;
uint8_t sentRGB[3][3]={};
rmt_data_t pulse[72];
float drift[]={.88,.83,.91},goal[]={.9,.9,.9};
float src[3][3]={},lastRGB[3][3]={};
int targetRGB[3][3]={};
bool wax[3]={};
uint32_t fadeAt[3]={},fadeDuration[3]={};
String hm(int m) {
  if(m<0)return "";
  char s[8];snprintf(s,sizeof(s),"%02d:%02d",m/60,m%60);return String(s);
}
void applyWindow(bool force=false){
  if(!autoOn || minuteNow<0 || sunset<0){prevWindow=-1;return;}
  int active=inEvening(minuteNow,sunset,offAt);
  if(force || active!=prevWindow){lit=active;custom=false;}
  prevWindow=active;
}
void clockTick(){
  time_t now=time(nullptr); if(now<1700000000)return;
  struct tm t;localtime_r(&now,&t);
  minuteNow=t.tm_hour*60+t.tm_min;
  if(t.tm_yday!=day){
    day=t.tm_yday;
    struct tm evening=t;evening.tm_hour=18;evening.tm_isdst=-1;mktime(&evening);
    if (USE_SUNSET) {
      // Interpret the local calendar as UTC to get the offset on this date.
      const time_t tLocal=mktime(&evening);
      struct tm inUTC;
      gmtime_r(&tLocal,&inUTC);
      inUTC.tm_isdst=evening.tm_isdst;
      const int offset=int(difftime(tLocal,mktime(&inUTC))/60.0);
      sunset=sunsetMinute(day,t.tm_year+1900,offset);
    }
  }
  applyWindow();
}
void testLights(){testing=true;testStart=millis();}
void pressButton(){
  static uint32_t downAt=0;static bool was=false;
  bool down=digitalRead(KEY)==LOW;
  if(down&&!was)downAt=millis();
  if(!down&&was){
    uint32_t held=millis()-downAt;
    if(held>=1600)testLights();
    else if(held>40){testing=false;custom=false;lit=!lit;}
  }
  was=down;
}
void drawLights(){
  uint32_t now=millis();static uint32_t frame=0;
  if(now-frame<32||!rmtOK)return;
  frame=now;
  struct timeval wall={};
  gettimeofday(&wall,nullptr);
  const uint64_t beatMs=wall.tv_sec>=1700000000?
      uint64_t(wall.tv_sec)*1000+wall.tv_usec/1000:now;
  if(testing && now-testStart>12000)testing=false;
  const bool hearth=scene==0&&!custom&&!testing&&flickerPct>0;
  uint8_t output[3][3];
  int n=0;
  for(int i=0;i<3;++i){
    int choice=random(1000);
    if(choice<(hearth?7:6))goal[i]=.46f;
    else if(choice<(hearth?110:95))goal[i]=.71f+.29f*random(100)/99.f;
    drift[i]+=(hearth?.24f:.21f)*(goal[i]-drift[i]);
    float flicker=drift[i]*(.96f+random(41)*.001f);
    float rgb[]={255,121,19};
    float gain=lit?brightness*.01f:0.f;
    if(testing){
      for(int k=0;k<3;k++)rgb[k]=(i==k)?255:0;
      gain=.54f;
    } else if(custom){
      float f=fadeDuration[i]?min(1.f,float(now-fadeAt[i])/fadeDuration[i]):1.f;
      for(int k=0;k<3;k++)rgb[k]=src[i][k]+(targetRGB[i][k]-src[i][k])*f;
      gain=wax[i]?flicker:1.f;
    } else if(scene==0){
      // Signed adjustment relative to the original Hearth effect. At -100
      // both brightness and color hold steady, at +50 match the tuned flame.
      float strength=1.f+flickerPct*.01f;
      float movement=.81f+strength*(flicker-.81f);
      gain*=constrain(movement,0.f,1.f);
      if(flickerPct<0)flicker=movement;
      rgb[1]=82+49*flicker;rgb[2]=7+9*flicker;
    } else if(scene==2){
      gain*=.71f+.29f*sin((beatMs%6000)*.00104719755f);
    } else if(scene==3){
      // Clock-based cue lets multiple connected trios alternate together.
      long epoch=time(nullptr);bool swap=epoch>1700000000?(epoch/6)%2:(now/6000)%2;
      if(i){rgb[0]=(i==1)^swap?255:12;rgb[1]=rgb[0]>100?10:192;rgb[2]=7;}
      gain*=.85f+.15f*flicker;
    } else if(scene==4)gain*=.72f+.28f*flicker;
    else if(scene==5){
      const int lane[]={1,0,2}; // Electrical order is center, left, right.
      holiday.sample(beatMs,lane[i],rgb);
    }
    for(int k=0;k<3;k++)lastRGB[i][k]=rgb[k]*gain;
    // Leave current headroom at a full-scale setting. Wire order is GRB.
    const int channels[]={1,0,2};
    for(int k:channels){
      uint8_t v=(uint8_t)constrain(lroundf(lastRGB[i][k]*.76f),0L,194L);
      output[i][k]=v;
      for(int bit=7;bit>=0;bit--){
        bool high=(v>>bit)&1;
        pulse[n].level0=1;pulse[n].duration0=high?16:8;
        pulse[n].level1=0;pulse[n].duration1=high?9:17;++n;
      }
    }
  }
  if(rmtWrite(DATA_OUT,pulse,n,20)){
    memcpy(sentRGB,output,sizeof(output));
    ++goodFrames;
  }
}
String yes(bool v){return v?"true":"false";}
bool permit(){
  if(admin.length() >= 12 && http.authenticate("trio",admin.c_str()))return true;
  http.requestAuthentication(DIGEST_AUTH,"Heritage Trio");return false;
}
String statusJson(){
  String s="{\"on\":"+yes(lit||testing)+",\"test\":"+yes(testing)+",\"mode\":"+String(scene)+",\"level\":"+String(brightness);
  s+=",\"flicker\":"+String(flickerPct);
  char colors[19];
  snprintf(colors,sizeof(colors),"%06x%06x%06x",(unsigned)holiday.colors[0],(unsigned)holiday.colors[1],(unsigned)holiday.colors[2]);
  s+=",\"colors\":\""+String(colors)+"\",\"fx\":"+String(holiday.fx)+",\"tempo\":"+String(holiday.tempo);
  s+=",\"span\":"+String(holiday.span)+",\"offset\":"+String(holiday.offset);
  char acts[9];
  snprintf(acts,sizeof(acts),"%02u%02u%02u%02u",unsigned(holiday.acts[0]),unsigned(holiday.acts[1]),unsigned(holiday.acts[2]),unsigned(holiday.acts[3]));
  s+=",\"acts\":\""+String(acts)+"\",\"row\":"+String(holiday.row);
  s+=",\"timerAvailable\":"+yes(USE_SUNSET)+",\"auto\":"+yes(autoOn)+",\"off\":\""+hm(offAt)+"\",\"clock\":\""+hm(minuteNow)+"\",\"sunset\":\""+hm(sunset)+"\"}";
  return s;
}
void statusPage(){
  http.sendHeader("Cache-Control","no-store");
  http.send(200,"application/json",statusJson());
}
// USB uses the same scene validation as Wi-Fi. USB never reads stored secrets.
void usbStatus(){
  String s=statusJson();
  s.remove(s.length()-1);
  // Last completed frame, in street order. USB-only boards run on uptime.
  char rgb[19];
  int j=0;
  for(int i:{1,0,2})for(int k=0;k<3;k++){
    snprintf(rgb+j,3,"%02x",unsigned(sentRGB[i][k]));
    j+=2;
  }
  s+=",\"rmt\":"+yes(rmtOK)+",\"frames\":"+String(goodFrames)+",\"sentRGB\":\""+String(rgb)+"\"";
  Serial.println("TRIOSTATUS "+s+",\"showMs\":"+String(millis())+"}");
}
void changeLights(const String& fields){
  const bool cable=fields.length()>0;
  auto field=[&](const char* name)->String{
    if(!cable)return http.arg(name);
    String k=String("&")+name+"=";
    int at=fields.indexOf(k);
    if(at<0)return String();
    at+=k.length();
    return fields.substring(at,fields.indexOf('&',at));
  };
  auto present=[&](const char* name)->bool{
    return cable?field(name).length()>0:http.hasArg(name);
  };
  auto reject=[&](const char* msg){
    if(cable)Serial.println("INVALID");
    else http.send(400,"text/plain",msg);
  };
  int nextFlicker=flickerPct;
  if(present("flicker")){
    String adjustment=field("flicker");
    nextFlicker=adjustment.toInt();
    if(nextFlicker < -100 || nextFlicker > 100 || String(nextFlicker)!=adjustment){
      reject("Invalid flicker adjustment");return;
    }
  }
  if(cable&&present("dim")){
    int level=field("dim").toInt();
    if(level<1||level>100){reject("Invalid brightness");return;}
    if(brightness!=level){brightness=level;dimPending=true;}
    if(nextFlicker!=flickerPct){flickerPct=nextFlicker;flickerPending=true;}
    dimAt=millis();
    usbStatus();return;
  }
  if(cable&&!present("power")&&!present("test")&&(!present("level")||!present("mode"))){
    reject("Missing setting");return;
  }
  if(present("test"))testLights();
  else if(present("power")){testing=custom=false;lit=field("power")=="1";}
  else{
    bool play=field("play")=="1";
    String h=play?hm(offAt):field("off");
    int hh,mm;
    if(h.length()!=5||sscanf(h.c_str(),"%2d:%2d",&hh,&mm)!=2||hh<0||hh>23||mm<0||mm>59||(hh>5&&hh<21)){
      reject("Choose an off time between 21:00 and 05:59.");return;
    }
    int nextMode=int(field("mode").toInt());
    if(nextMode==5){
      Holiday next=holiday;
      String c=field("colors");
      next.fx=field("fx").toInt();next.tempo=field("tempo").toInt();
      next.span=field("span").toInt();
      if(present("offset"))next.offset=field("offset").toInt();
      if(present("row"))next.row=field("row").toInt();
      bool valid=c.length()==18 && present("fx");
      if(present("acts")){
        String acts=field("acts");
        if(acts.length()!=8)valid=false;
        else for(int i=0;i<4;i++){
          char a=acts[2*i],b=acts[2*i+1];
          if(a<'0'||a>'1'||b<'0'||b>'9'){valid=false;break;}
          next.acts[i]=(a-'0')*10+b-'0';
        }
      }else if(next.fx==Holiday::SHOW)valid=false;
      valid=valid && next.valid();
      for(unsigned k=0;k<c.length();k++)if(!isxdigit(c[k]))valid=false;
      if(!valid){reject("Invalid holiday show");return;}
      for(int k=0;k<3;k++)next.colors[k]=strtoul(c.substring(k*6,k*6+6).c_str(),nullptr,16);
      holiday=next;pref.putBytes("holiday",&holiday,sizeof(holiday));
    }
    int end=hh*60+mm;bool a=USE_SUNSET && (play?autoOn:field("auto")=="1");
    bool recheck=(end!=offAt||a!=autoOn);
    offAt=end;autoOn=a;custom=testing=false;
    scene=constrain(nextMode,0,5);
    if(scene==0&&nextFlicker!=flickerPct){
      flickerPct=nextFlicker;flickerPending=true;
    }
    if(flickerPending){pref.putInt("flicker",flickerPct);flickerPending=false;}
    brightness=constrain(int(field("level").toInt()),1,100);
    dimPending=false;
    pref.putInt("scene",scene);pref.putInt("bright",brightness);
    pref.putBool("auto",autoOn);pref.putInt("off",offAt);
    if(recheck)applyWindow(true);
    if(play)lit=true;
  }
  if(cable)usbStatus();else statusPage();
}
void change(){
  if(!permit())return;
  // Only accept the bundled page's AJAX requests. No cross-origin access.
  if(http.header("X-Trio")!="1"){http.send(403,"text/plain","Use the local controller page.");return;}
  changeLights(String());
}
void connectServices(){
  if(!ssid.length()||admin.length()<12||WiFi.status()!=WL_CONNECTED||started)return;
  configTzTime(TZ_RULE,"pool.ntp.org","time.cloudflare.com");
  if(MDNS.begin(host.c_str()))MDNS.addService("http","tcp",80);
  http.on("/",HTTP_GET,[](){if(permit())http.send_P(200,"text/html;charset=utf-8",PAGE);});
  http.on("/status",HTTP_GET,[](){if(permit())statusPage();});
  http.on("/save",HTTP_POST,change);
  http.on("/show",HTTP_POST,change);
  http.on("/program",HTTP_POST,change);
  static const char *headers[]={"X-Trio"};
  http.collectHeaders(headers,1);
  http.begin();started=true;
}
// Optional Wi-Fi setup over the physical USB connection only.
// No credentials in the sketch. The board does not echo setup fields.
static int pairStep = 0, pairUnit = 0;
static String pairName, pairWifi, pairLogin;
static uint32_t pairLast = 0;

void endPairing(const char *message) {
  pairStep = pairUnit = 0;
  pairName = pairWifi = pairLogin = "";
  Serial.println(message);
}

void checkPairTimeout() {
  if (pairStep && uint32_t(millis() - pairLast) >= 180000UL)
    endPairing("Timed out. Send PAIR 1 to start again.");
}

bool pairingInput(const String &line) {
  if (!pairStep) {
    if (!line.startsWith("PAIR ")) return false;
    String unit = line.substring(5);
    if (unit.length() < 1 || unit.length() > 2 || unit[0] == '0' ||
        unit[0] < '1' || unit[0] > '9' ||
        (unit.length() == 2 && (unit[1] < '0' || unit[1] > '9'))) {
      Serial.println("Send PAIR followed by a unit number from 1 to 99.");
      return true;
    }
    pairUnit = unit.toInt();
    pairStep = 1;
    pairLast = millis();
    Serial.println("Use a private computer. Input may stay in terminal history.");
    Serial.println("Send an empty line or reset to cancel. Enter the 2.4 GHz Wi-Fi name:");
    return true;
  }
  pairLast = millis();
  if (!line.length()) {
    endPairing("Canceled. No settings changed.");
    return true;
  }
  for (unsigned i=0; i<line.length(); ++i) {
    unsigned char ch = line[i];
    if (ch < 32 || ch == 127 || (pairStep >= 3 && ch > 126)) {
      endPairing("Invalid characters. Start again with PAIR and your unit number.");
      return true;
    }
  }
  switch (pairStep) {
    case 1:
      if (line.length() > 32) { endPairing("Wi-Fi name too long. Setup canceled."); break; }
      pairName = line;
      pairStep = 2;
      Serial.println("Enter the Wi-Fi password (8 to 63 bytes):");
      break;
    case 2:
      if (line.length()<8 || line.length()>63) { endPairing("Invalid Wi-Fi password length. Setup canceled."); break; }
      pairWifi = line;
      pairStep = 3;
      Serial.println("Choose a different controller password (12 to 48 printable ASCII characters):");
      break;
    case 3:
      if (line.length()<12 || line.length()>48 || line == pairWifi) {
        endPairing("Choose a separate controller password of the required length. Setup canceled.");
        break;
      }
      pairLogin = line;
      pairStep = 4;
      Serial.println("Repeat the controller password:");
      break;
    case 4:
      if (line != pairLogin) { endPairing("Passwords did not match. Setup canceled."); break; }
      pairStep = 5;
      Serial.println("Replace this board's Wi-Fi settings and restart? Send SAVE to confirm.");
      break;
    case 5:
      if (line != "SAVE") { endPairing("Canceled. No settings changed."); break; }
      // Commit the network name last, so incomplete writes cannot join a network.
      if ((pref.isKey("ssid") && !pref.remove("ssid")) ||
          !pref.putInt("id",pairUnit) ||
          pref.putString("wifi",pairWifi) != pairWifi.length() ||
          pref.putString("admin",pairLogin) != pairLogin.length() ||
          pref.putString("ssid",pairName) != pairName.length()) {
        endPairing("Storage error. Check the board and run setup again.");
        break;
      }
      endPairing("SAVED");
      Serial.flush(); delay(250); ESP.restart();
      break;
  }
  return true;
}
void serialCommand(String line){
  if(pairingInput(line))return;
  if(line=="HELLO"){
    Serial.println("TRIOMAKER "+host+" "+(started?WiFi.localIP().toString():"-"));return;
  }
  if(line=="FORGET WIFI"){
    pref.remove("ssid");pref.remove("wifi");pref.remove("admin");pref.putBool("auto",false);
    Serial.println("CLEARED");Serial.flush();delay(250);ESP.restart();return;
  }
  if(line=="TEST"){testLights();Serial.println("TEST OK");return;}
  if(line=="USBSTATUS"||line.startsWith("USBCTRL ")){
    if(ssid.length()||admin.length()){Serial.println("TRIOSTATUS WIFI");return;}
    if(line=="USBSTATUS")usbStatus();
    else changeLights("&"+line.substring(8)+"&");
    return;
  }
}
void setup(){
  Serial.begin(115200);
  pinMode(KEY,INPUT_PULLUP);
  rmtOK=rmtInit(DATA_OUT,RMT_TX_MODE,RMT_MEM_NUM_BLOCKS_1,20000000);
  pref.begin("trio_maker",false);
  size_t saved=pref.getBytesLength("holiday");
  if(saved==sizeof(holiday)||saved==offsetof(Holiday,row)){
    if(pref.getBytes("holiday",&holiday,saved)!=saved||!holiday.valid())holiday=Holiday{};
  }
  brightness=pref.getInt("bright",24);scene=pref.getInt("scene",0);
  int savedFlicker=pref.getInt("flicker",50);
  flickerPct=constrain(savedFlicker,-100,100);
  autoOn=USE_SUNSET && pref.getBool("auto",false);offAt=pref.getInt("off",1380);
  host="window-candelabra-"+String(pref.getInt("id",1));
  ssid=pref.getString("ssid","");pass=pref.getString("wifi","");admin=pref.getString("admin","");
  lit=!autoOn||!ssid.length();
  if(ssid.length() && pass.length()>=8 && admin.length()>=12){
    WiFi.persistent(false);WiFi.setHostname(host.c_str());WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);WiFi.begin(ssid.c_str(),pass.c_str());
  }
}
void loop(){
  checkPairTimeout();
  while(Serial.available()){
    char c=Serial.read();
    if(c=='\n'){serialCommand(serialLine);serialLine="";}
    else if(c!='\r' && serialLine.length()<350)serialLine+=c;
  }
  pressButton();drawLights();
  // Coalesce slider events into a single preferences update after release.
  if((dimPending||flickerPending)&&millis()-dimAt>=1200){
    if(dimPending){pref.putInt("bright",brightness);dimPending=false;}
    if(flickerPending){pref.putInt("flicker",flickerPct);flickerPending=false;}
  }
  static uint32_t tick=0;
  if(millis()-tick>=1000){tick=millis();connectServices();clockTick();}
  if(started)http.handleClient();
  delay(2);
}
