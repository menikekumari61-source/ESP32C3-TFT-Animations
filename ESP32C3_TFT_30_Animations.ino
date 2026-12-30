#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <math.h>

#define TFT_CS 3
#define TFT_DC 0
#define TFT_RST 1
#define TFT_SCLK 4
#define TFT_MOSI 6

#define W 160
#define H 80

#define BLACK 0x0000
#define WHITE 0xFFFF

#define FRAME_MS 35
#define SCENE_MS 6500

Adafruit_ST7735 tft(TFT_CS,TFT_DC,TFT_RST);
GFXcanvas16 fb(W,H);

float A=0;
uint8_t scene=0;

unsigned long lastFrame=0;
unsigned long sceneTime=0;

const uint16_t paletteFX[]={
  0x07FF,0xF81F,0xFFE0,0x07E0,
  0xF800,0xFFFF,0xFD20,0xA81F,
  0x05FF,0xFBE0,0x7DFF,0xF99F
};

uint16_t fxColor(int n){
  return paletteFX[(n%12+12)%12];
}

void fxLine(float x1,float y1,float x2,float y2,uint16_t c){
  fb.drawLine((int)x1,(int)y1,(int)x2,(int)y2,c);
}

void fxCircle(int x,int y,int r,uint16_t c){
  fb.drawCircle(x,y,r,c);
}

void fxFillCircle(int x,int y,int r,uint16_t c){
  fb.fillCircle(x,y,r,c);
}

void fxPolygon(float x,float y,float r,int sides,float rot,int color){
  float px=x+r*cos(rot);
  float py=y+r*sin(rot);

  for(int i=1;i<=sides;i++){
    float a=rot+i*6.2831853/sides;
    float nx=x+r*cos(a);
    float ny=y+r*sin(a);

    fxLine(px,py,nx,ny,fxColor(color+i));

    px=nx;
    py=ny;
  }
}

// 1. 3D CUBE
void sceneCube(){
  int x[8],y[8];
  float a=A,b=A*0.72;

  for(int i=0;i<8;i++){
    float px=(i&1)?1:-1;
    float py=(i&2)?1:-1;
    float pz=(i&4)?1:-1;

    float xx=px*cos(a)-pz*sin(a);
    float zz=px*sin(a)+pz*cos(a);
    float yy=py*cos(b)-zz*sin(b);

    float z=py*sin(b)+zz*cos(b);
    float k=1.0/(1.0+z*0.15);

    x[i]=80+xx*24*k;
    y[i]=40+yy*24*k;
  }

  for(int i=0;i<8;i++){
    for(int j=i+1;j<8;j++){
      if(__builtin_popcount(i^j)==1){
        fxLine(x[i],y[i],x[j],y[j],fxColor(i+j));
      }
    }
  }

  fxCircle(80,40,3,WHITE);
}

// 2. 3D SPHERE
void sceneSphere(){
  for(int i=0;i<5;i++){
    int r=8+i*4;
    fxCircle(80,40,r,fxColor(i+3));
  }

  for(int i=0;i<8;i++){
    float a=A+i*0.785;
    int x=80+cos(a)*24;
    int y=40+sin(a)*18;
    fxCircle(x,y,3,fxColor(i));
  }

  fxLine(55,40,105,40,WHITE);
  fxLine(80,15,80,65,WHITE);
}

// 3. HEART
void sceneHeart(){
  int ox=0,oy=0;

  for(int i=0;i<=180;i++){
    float a=i*0.0349;
    float x=16*pow(sin(a),3);
    float y=13*cos(a)-5*cos(2*a)-2*cos(3*a)-cos(4*a);

    int nx=80+x*1.65;
    int ny=42-y*1.65;

    if(i>0) fxLine(ox,oy,nx,ny,fxColor(i/8));

    ox=nx;
    oy=ny;
  }
}

// 4. NEON STAR
void sceneStar(){
  fxPolygon(80,40,29,5,A,0);
  fxPolygon(80,40,19,5,-A*1.4,3);
  fxPolygon(80,40,9,5,A*2,6);
}

// 5. FLOWER
void sceneFlower(){
  for(int i=0;i<10;i++){
    float a=A+i*0.628;
    int x=80+cos(a)*19;
    int y=40+sin(a)*19;

    fxCircle(x,y,8,fxColor(i));
    fxCircle(x,y,6,fxColor(i+2));
  }

  fxFillCircle(80,40,7,0xFFE0);
}

// 6. GALAXY
void sceneGalaxy(){
  for(int arm=0;arm<3;arm++){
    int ox=80,oy=40;

    for(int i=1;i<24;i++){
      float r=i*1.25;
      float a=A+i*0.32+arm*2.094;

      int x=80+cos(a)*r;
      int y=40+sin(a)*r*0.55;

      fxLine(ox,oy,x,y,fxColor(i+arm*3));

      ox=x;
      oy=y;
    }
  }

  fxFillCircle(80,40,4,WHITE);
}

// 7. BUTTERFLY
void sceneButterfly(){
  float f=sin(A*4)*7;

  fxCircle(61,32-f,12,fxColor(1));
  fxCircle(61,50+f,10,fxColor(2));
  fxCircle(99,32+f,12,fxColor(3));
  fxCircle(99,50-f,10,fxColor(4));

  fxLine(80,24,80,57,WHITE);
  fxLine(80,27,71,17,fxColor(5));
  fxLine(80,27,89,17,fxColor(6));
}

// 8. CRYSTAL
void sceneCrystal(){
  fxPolygon(80,40,29,6,A,0);
  fxPolygon(80,40,20,6,-A,3);
  fxPolygon(80,40,10,6,A*2,6);

  for(int i=0;i<6;i++){
    float a=A+i*1.047;
    fxLine(80,40,80+29*cos(a),40+29*sin(a),WHITE);
  }
}

// 9. ROCKET
void sceneRocket(){
  float a=A*0.5;
  int x=80+sin(a)*12;
  int y=40+cos(a)*7;

  fb.fillTriangle(x,y-26,x-10,y+13,x+10,y+13,WHITE);

  fb.fillTriangle(x-10,y+8,x-20,y+22,x-7,y+17,fxColor(1));
  fb.fillTriangle(x+10,y+8,x+20,y+22,x+7,y+17,fxColor(2));

  fxFillCircle(x,y-5,5,fxColor(0));

  fb.fillTriangle(x-5,y+13,x,y+28+sin(A*5)*5,
                  x+5,y+13,fxColor(3));
}

// 10. PLANET
void scenePlanet(){
  fxCircle(80,40,23,fxColor(0));
  fxCircle(80,40,21,fxColor(2));
  fxCircle(80,40,17,fxColor(3));

  for(int i=0;i<3;i++){
    float a=A+i*1.047;
    int x=80+cos(a)*33;
    int y=40+sin(a)*10;
    fxFillCircle(x,y,3,fxColor(i+4));
  }

  fxLine(48,40,112,40,fxColor(1));
}

// 11. DNA
void sceneDNA(){
  for(int i=0;i<30;i++){
    float y=5+i*2.4;
    float a=A+i*0.27;
    float s=sin(a);

    int x1=80+s*29;
    int x2=80-s*29;

    fxLine(x1,y,x2,y,fxColor(i));
    fxCircle(x1,y,2,fxColor(1));
    fxCircle(x2,y,2,fxColor(3));
  }
}

// 12. TORNADO
void sceneTornado(){
  for(int i=0;i<15;i++){
    float r=5+i*1.5;
    float y=10+i*4;
    float a=A+i*0.6;

    int x=80+cos(a)*r;
    int yy=y+sin(a)*3;

    fxLine(x-r*0.6,yy,x+r*0.6,yy,fxColor(i));
  }
}

// 13. SOUND WAVE
void sceneSound(){
  int ox=0,oy=40;

  for(int x=0;x<W;x+=2){
    int y=40+sin(x*0.12+A*3)*18*cos(x*0.035+A);

    if(x>0) fxLine(ox,oy,x,y,fxColor(x/8));

    ox=x;
    oy=y;
  }
}

// 14. INFINITY
void sceneInfinity(){
  int ox=80,oy=40;

  for(int i=0;i<=180;i++){
    float a=i*0.035+A;
    float d=1+sin(a)*sin(a);

    int x=80+35*cos(a)/d;
    int y=40+35*sin(a)*cos(a)/d;

    if(i) fxLine(ox,oy,x,y,fxColor(i/8));

    ox=x;
    oy=y;
  }
}

// 15. SPIRAL
void sceneSpiral(){
  int ox=80,oy=40;

  for(int i=0;i<180;i++){
    float a=i*0.12+A;
    float r=i*0.15;

    int x=80+cos(a)*r;
    int y=40+sin(a)*r*0.5;

    if(i) fxLine(ox,oy,x,y,fxColor(i/15));

    ox=x;
    oy=y;
  }
}

// 16. ATOM
void sceneAtom(){
  for(int i=0;i<3;i++){
    float a=A+i*1.047;
    int x=80+cos(a)*28;
    int y=40+sin(a)*9;

    fxLine(80,40,x,y,fxColor(i));
    fxCircle(x,y,9,fxColor(i+3));
  }

  fxFillCircle(80,40,5,WHITE);
}

// 17. COMET
void sceneComet(){
  float a=A*1.4;
  int x=80+cos(a)*30;
  int y=40+sin(a)*22;

  fxLine(x,y,x-cos(a)*35,y-sin(a)*25,fxColor(0));
  fxLine(x,y,x-cos(a)*25,y-sin(a)*18,fxColor(2));

  fxFillCircle(x,y,5,WHITE);
}

// 18. MOUNTAIN
void sceneMountain(){
  int s=sin(A)*7;

  fxLine(0,68,30+s,30,fxColor(0));
  fxLine(30+s,30,60,68,fxColor(1));
  fxLine(35,68,100+s,12,fxColor(2));
  fxLine(100+s,12,155,68,fxColor(3));

  fxLine(30+s,30,40+s,44,WHITE);
  fxLine(100+s,12,112+s,30,WHITE);
  fxLine(0,69,159,69,fxColor(4));
}

// 19. FISH
void sceneFish(){
  int x=80+sin(A)*15;

  fxCircle(x,40,14,fxColor(0));
  fxCircle(x,40,12,fxColor(2));

  fb.fillTriangle(x-12,40,x-35,23,x-35,57,fxColor(3));

  fxFillCircle(x+7,36,2,WHITE);
  fxFillCircle(x+8,36,1,BLACK);
}

// 20. MANDALA
void sceneMandala(){
  for(int i=0;i<12;i++){
    float a=A+i*0.5236;
    int x=80+cos(a)*23;
    int y=40+sin(a)*23;

    fxCircle(x,y,9,fxColor(i));
    fxCircle(x,y,5,fxColor(i+2));
    fxLine(80,40,x,y,fxColor(i+4));
  }

  fxCircle(80,40,13,WHITE);
  fxCircle(80,40,5,fxColor(2));
}

// 21. CYBER TUNNEL
void sceneTunnel(){
  for(int i=0;i<8;i++){
    float r=4+i*5;
    fxPolygon(80,40,r,4,A*0.4+i*0.08,i);
  }

  fxLine(80,0,80,80,fxColor(2));
  fxLine(0,40,160,40,fxColor(3));
}

// 22. RADAR
void sceneRadar(){
  fxCircle(80,40,12,fxColor(0));
  fxCircle(80,40,23,fxColor(1));
  fxCircle(80,40,34,fxColor(2));

  float a=A*2;

  fxLine(80,40,80+36*cos(a),40+36*sin(a),WHITE);
  fxLine(80,40,80+26*cos(a-0.2),40+26*sin(a-0.2),fxColor(3));
}

// 23. BOUNCING BALL
void sceneBall(){
  float y=40+sin(A*2)*24;
  float x=80+cos(A)*40;

  fxCircle(80,40,28,fxColor(0));
  fxCircle(80,40,20,fxColor(2));
  fxFillCircle(x,y,8,fxColor(3));
  fxCircle(x,y,8,WHITE);
}

// 24. ELECTRIC
void sceneElectric(){
  for(int i=0;i<7;i++){
    int x=15+i*21;
    int ox=x;
    int oy=0;

    for(int j=1;j<=8;j++){
      int nx=x+sin(A*3+j+i)*5;
      int ny=j*10;

      fxLine(ox,oy,nx,ny,fxColor(i+j));

      ox=nx;
      oy=ny;
    }
  }
}

// 25. ROTATING POLYGONS
void scenePolygons(){
  fxPolygon(80,40,30,3,A,0);
  fxPolygon(80,40,26,4,-A,2);
  fxPolygon(80,40,20,5,A*1.5,4);
  fxPolygon(80,40,13,6,-A*1.5,6);
}

// 26. WAVE RINGS
void sceneRings(){
  for(int i=0;i<9;i++){
    int r=5+i*4+sin(A*2+i)*3;
    fxCircle(80,40,r,fxColor(i));
  }
}

// 27. ECLIPSE
void sceneEclipse(){
  fxFillCircle(80,40,25,fxColor(2));
  fxFillCircle(80+cos(A)*12,40+sin(A)*8,23,BLACK);
  fxCircle(80,40,26,WHITE);
}

// 28. GEARS
void sceneGears(){
  for(int g=0;g<2;g++){
    int x=g?112:48;
    int y=40;
    float a=A*(g?-1:1);

    fxCircle(x,y,15,fxColor(g));
    fxCircle(x,y,8,fxColor(g+3));

    for(int i=0;i<8;i++){
      float b=a+i*0.785;

      fxLine(
        x+14*cos(b),y+14*sin(b),
        x+22*cos(b),y+22*sin(b),
        fxColor(i+g)
      );
    }
  }
}

// 29. SPHERE + HEART
void sceneMix1(){
  sceneSphere();
  sceneHeart();
}

// 30. GALAXY + MANDALA
void sceneMix2(){
  sceneGalaxy();
  sceneMandala();
}

void drawCurrentScene(){
  switch(scene){
    case 0: sceneCube(); break;
    case 1: sceneSphere(); break;
    case 2: sceneHeart(); break;
    case 3: sceneStar(); break;
    case 4: sceneFlower(); break;
    case 5: sceneGalaxy(); break;
    case 6: sceneButterfly(); break;
    case 7: sceneCrystal(); break;
    case 8: sceneRocket(); break;
    case 9: scenePlanet(); break;
    case 10: sceneDNA(); break;
    case 11: sceneTornado(); break;
    case 12: sceneSound(); break;
    case 13: sceneInfinity(); break;
    case 14: sceneSpiral(); break;
    case 15: sceneAtom(); break;
    case 16: sceneComet(); break;
    case 17: sceneMountain(); break;
    case 18: sceneFish(); break;
    case 19: sceneMandala(); break;
    case 20: sceneTunnel(); break;
    case 21: sceneRadar(); break;
    case 22: sceneBall(); break;
    case 23: sceneElectric(); break;
    case 24: scenePolygons(); break;
    case 25: sceneRings(); break;
    case 26: sceneEclipse(); break;
    case 27: sceneGears(); break;
    case 28: sceneMix1(); break;
    case 29: sceneMix2(); break;
  }
}

void setup(){
  SPI.begin(TFT_SCLK,-1,TFT_MOSI,TFT_CS);

  tft.initR(INITR_MINI160x80);
  tft.setRotation(3);
  tft.setSPISpeed(16000000);

  tft.fillScreen(BLACK);
  fb.fillScreen(BLACK);

  sceneTime=millis();
}

void loop(){
  unsigned long now=millis();

  if(now-lastFrame<FRAME_MS)return;

  lastFrame=now;
  A+=0.055;

  if(now-sceneTime>=SCENE_MS){
    scene++;
    if(scene>=30)scene=0;
    sceneTime=now;
  }

  // RAM framebuffer only
  fb.fillScreen(BLACK);

  drawCurrentScene();

  // Complete frame transfer
  tft.drawRGBBitmap(0,0,fb.getBuffer(),W,H);
}
