#include <SPI.h>
#include <TFT_22_ILI9225.h>

extern uint8_t Terminal11x16[];

#define TFT_RST 4
#define TFT_RS  2
#define TFT_CS  5
#define page1_button 25
#define page2_button 26
#define page3_button 27

TFT_22_ILI9225 tft(
  TFT_RST,
  TFT_RS,
  TFT_CS,
  23,   // MOSI
  18,   // SCK
  -1
);

void setup()
{
  pinMode(page1_button,INPUT);
  pinMode(page2_button,INPUT);
  pinMode(page3_button,INPUT);

  SPI.begin(18, -1, 23, 5);

  tft.begin();

  tft.clear();

  // tft.setBackgroundColor(COLOR_BLUE);

  // tft.setFont(Terminal11x16);

  // tft.setOrientation(3);

  // tft.drawText(20,40,"ESP32",COLOR_WHITE);
  // tft.drawText(20,80,"ILI9225",COLOR_YELLOW);
}

void page1()
{
  tft.setOrientation(0);

  tft.fillRectangle(0,0,175,219,COLOR_BLUE);

  tft.setBackgroundColor(COLOR_BLUE);

  tft.setFont(Terminal11x16);

  tft.setOrientation(3);

  tft.drawText(100,60,"PAGE1",COLOR_RED);
}

void page2()
{
  tft.setOrientation(0);

  tft.fillRectangle(0,0,175,219,COLOR_GREEN);

  tft.setBackgroundColor(COLOR_GREEN);

  tft.setFont(Terminal11x16);

  tft.setOrientation(3);

  tft.drawText(100,60,"PAGE2",COLOR_BLUE);
}

void pagehome()
{
  tft.setOrientation(0);

  tft.fillRectangle(0,0,175,219,COLOR_WHITE);

  tft.setBackgroundColor(COLOR_WHITE);

  tft.setFont(Terminal11x16);

  tft.setOrientation(3);

  tft.drawText(100,60,"PAGE_HOME",COLOR_YELLOW);
}

void page3()
{
  tft.setOrientation(0);

  tft.fillRectangle(0,0,175,219,COLOR_RED);

  tft.setBackgroundColor(COLOR_RED);

  tft.setFont(Terminal11x16);

  tft.setOrientation(3);

  tft.drawText(100,60,"PAGE3",COLOR_GREEN);
}

void loop()
{
  if (!(digitalRead(page1_button)))
  {
  page1();
  }
  if (!(digitalRead(page2_button)))
  {
    page2();
  }
  if (!(digitalRead(page3_button)))
  {
    page3();
  }
  // else
  // {
  //   pagehome();
  // }
}