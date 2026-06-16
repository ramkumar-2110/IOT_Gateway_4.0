#include <SPI.h>
#include <TFT_22_ILI9225.h>
#include "logo.h"

extern uint8_t Terminal11x16[];

#define TFT_RST 4
#define TFT_RS  2
#define TFT_CS  5
#define NEXT_PAGE_BUTTON 27

uint8_t currentPage = 1;
bool lastButtonState = HIGH;

TFT_22_ILI9225 tft(
  TFT_RST,
  TFT_RS,
  TFT_CS,
  23,   // MOSI
  18,   // SCK
  -1
);

void drawLogo()
{
  tft.setOrientation(3);

  for (int y = 0; y < IMAGE_HEIGHT; y++)
  {
    for (int x = 0; x < IMAGE_WIDTH; x++)
    {
      uint16_t color =
          pgm_read_word(&logo565[y * IMAGE_WIDTH + x]);

      tft.drawPixel(x, y, color);
    }
  }
}

void page1()
{
    tft.fillRectangle(0,0,tft.maxX(),tft.maxY(),COLOR_BLUE);

    tft.setBackgroundColor(COLOR_BLUE);
    tft.setFont(Terminal11x16);
    tft.drawText(60,80,"PAGE 1",COLOR_WHITE);
}

void page2()
{
    tft.fillRectangle(0,0,tft.maxX(),tft.maxY(),COLOR_GREEN);

    tft.setBackgroundColor(COLOR_GREEN);
    tft.setFont(Terminal11x16);
    tft.drawText(60,80,"PAGE 2",COLOR_BLACK);
}

void page3()
{
    tft.fillRectangle(0,0,tft.maxX(),tft.maxY(),COLOR_RED);

    tft.setBackgroundColor(COLOR_RED);
    tft.setFont(Terminal11x16);
    tft.drawText(60,80,"PAGE 3",COLOR_WHITE);
}

void nextPage()
{
    currentPage++;

    if(currentPage > 3)
        currentPage = 1;

    switch(currentPage)
    {
        case 1:
            page1();
            break;

        case 2:
            page2();
            break;

        case 3:
            page3();
            break;
    }
}

void setup()
{
    pinMode(NEXT_PAGE_BUTTON, INPUT_PULLUP);

    SPI.begin(18, -1, 23, 5);

    tft.begin();
    tft.clear();

    // Logo Page
    drawLogo();

    delay(3000);

    page1();
}

void loop()
{
    bool buttonState = digitalRead(NEXT_PAGE_BUTTON);

    // Detect HIGH -> LOW transition
    if(lastButtonState == HIGH && buttonState == LOW)
    {
        delay(30); // debounce

        if(digitalRead(NEXT_PAGE_BUTTON) == LOW)
        {
            nextPage();

            // Wait until button released
            while(digitalRead(NEXT_PAGE_BUTTON) == LOW);
        }
    }

    lastButtonState = buttonState;
}