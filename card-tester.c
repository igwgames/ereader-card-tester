#include <stdio.h>

#include "def.h"
#include "erapi.h"

#if IS_JAPAN == 1
// NOTE: in theory DrawAsciiText would be more efficient and should live
// _somewhere_ but I can't find it... #define DrawText(a, b, c, d)
// ERAPI_FUNC_X4(0x2f7, a, (b << 8) | c, (u32)d)
#include "region-defines-jp.h"
#define DrawText(a, b, c, d) \
  ERAPI_FUNC_X4(0x299, a, (b << 8) | c, (u32)convertToShiftJIS(d))
#else
#include "region-defines-us.h"
#define DrawText(a, b, c, d) ERAPI_FUNC_X4(0x299, a, (b << 8) | c, (u32)d)
#endif

extern int __end[];

#define BALL_SPRITE_TILE 4118
#define WALL_SPRITE_TILE 4105

#define CLOSEST_SPRITE_NOT_FOUND 187
#define CARD_HEADER_LEN 12

#define BG_GAMEPLAY 2
#define BG_FOREGROUND 36
#define BG_BACKGROUND 12

#define SCAN_SUCCESS 0
#define SCAN_READ_ERROR 1
#define SCAN_USER_CANCEL 2
#define SCAN_TIMEOUT 4
#define SCAN_REGION_ERROR 5

// NOTE: Retired, use SFX_SUCCESS if unequal, else DINGDONG
#define SFX_OK_DIFF_CHECKSUM 2

#define SFX_SUCCESS 3
#define SFX_ERR_FAST 4
#define SFX_READ_ERROR 785
#define SFX_TIMEOUT 786
#define SFX_REGION_ERROR 784
#define SFX_SCAN_OPEN 151
#define SFX_SCAN_CLOSE 152
#define SFX_SUCCESS_DINDONG 87

#define MUSIC_TRACK 129

#define MAX_DATA_LEN 4096
#define DATA_HEADER_LEN 12

const u16 palette[] = {0x7FFF, 0x0000, 0x6573};

u8 cardData[MAX_DATA_LEN] __attribute__((aligned(4)));

u32 currentChecksum;
u32 lastChecksum;
u32 hasDoneFirstchecksum = 0;

// Calculate crc32 checksum of card data (including header, for now...)
u32 getChecksum(u32 startAt) {
  u32 byte, crc, mask;

  crc = 0xFFFFFFFF;
  for (u32 i = startAt; i < MAX_DATA_LEN; i++) {
    byte = cardData[i];  // Get next byte.
    crc = crc ^ byte;
    for (int j = 7; j >= 0; j--) {  // Do eight times.
      mask = -(crc & 1);
      crc = (crc >> 1) ^ (0xEDB88320 & mask);
    }
  }
  return ~crc;
}

// WARNING: This is very clumsy and cuts corners to save space. (eg symbols)
// DO NOT COPY THIS WITHOUT THINKING CRITICALLY.
u16 tempShiftJIS[64];
u8* convertToShiftJIS(u8* str) {
  u32 i;
  u8 c;
  for (i = 0; i < 64 && str[i] != 0; i++) {
    c = str[i];
    if (c == ' ') {
      // Full-width space (0x8140)
      tempShiftJIS[i] = 0x4081;
    } else if (c <= '9') {
      // Full-width '0'-'9' (0x824F - 0x8258)
      tempShiftJIS[i] = 0x4f82 + ((c - '0') << 8);
    } else if (c <= 'Z') {
      // Full-width 'A'-'Z' (0x8260 - 0x8279)
      tempShiftJIS[i] = 0x6082 + ((c - 'A') << 8);
    } else if (c <= 'z') {
      // Full-width 'a'-'z' (0x8281 - 0x829A)
      tempShiftJIS[i] = 0x8182 + ((c - 'a') << 8);
    } else {
      tempShiftJIS[i] = c;
    }
  }
  // null terminate
  tempShiftJIS[i] = 0;
  return (u8*)&(tempShiftJIS[0]);
}

void waitForStart(void) {
  // Wait for A/Start
  ERAPI_RenderFrame(1);  // Discard any existing input
  while (!(ERAPI_GetKeyStateSticky() & (ERAPI_KEY_A | ERAPI_KEY_START))) {
    // Do nothing :>
    ERAPI_RenderFrame(1);
  }
  ERAPI_RenderFrame(1);
}

u32 appendNumberTo(char* data, u32 pos, u32 number, u32 includeAllDigits) {
  u32 temp[9];
  u32 thisChar;
  for (u32 i = 0; i < 8; i++) {
    thisChar = ((number >> (i << 2)) & 0xf);
    temp[7 - i] = thisChar + (thisChar > 9 ? (CHAR_A - 10) : CHAR_0);
  }

  for (u32 i = 0; i < 8; ++i) {
    if (includeAllDigits || (temp[i] != CHAR_0 || i == 7)) {
      data[pos] = (temp[i] & 0xff);
      ++pos;
    }
  }
  data[pos] = 0;
  return pos;
}

u32 appendStringTo(char* data, u32 pos, char* appendMe) {
  while (*appendMe != 0) {
    data[pos] = *appendMe;
    ++appendMe;
    ++pos;
  }
  data[pos] = 0;
  return pos;
}
// quick/dirty implementation to avoid pulling in standard lib memfill/etc
void memclear(void* dest, u32 n) {
  u16* ptr = (u16*)dest;

  while (n-- > 0) {
    *ptr++ = 0;
  }
}

void showCardInfo(ERAPI_HANDLE_REGION region, u32 regionError) {
  u8 infoLine1[29];
  u8 infoLine2[29];
  u32 tempPos = 0;
  u32 isNes = cardData[8] & 0b0100;
  lastChecksum = currentChecksum;
  currentChecksum = getChecksum(isNes ? 0 : CARD_HEADER_LEN);
  ERAPI_ClearRegion(region);
  tempPos = appendStringTo(infoLine1, tempPos,
                           regionError ? TEXT_REGION_ERROR : TEXT_SCAN_SUCCESS);
  tempPos = appendStringTo(infoLine1, tempPos,
                           isNes ? TEXT_FORMAT_NES : TEXT_FORMAT_BIN);
  tempPos = 0;
  tempPos = appendStringTo(infoLine2, tempPos, TEXT_CHECKSUM);
  tempPos = appendNumberTo(infoLine2, tempPos, currentChecksum, 1);
  if (!hasDoneFirstchecksum) {
    hasDoneFirstchecksum = 1;
  } else {
    tempPos = appendStringTo(
        infoLine2, tempPos,
        (currentChecksum == lastChecksum) ? TEXT_EQPREV : TEXT_NEPREV);
  }

  DrawText(region, 4, 4, infoLine1);
  DrawText(region, 4, 20, infoLine2);
}

int main(void) {
  ERAPI_HANDLE_REGION topRegion, cardDataRegion, bottomRegion;

  // Why u32? Believe it or not, memory savings! Smaller values use more prg
  u32 key;
  u8* cardDataPointer = &(cardData[0]);
  u32 cardScanResult;
  u32 musicState = 1;

  // init
  ERAPI_InitMemory((ERAPI_RAM_END - (u32)__end) >> 10);
  ERAPI_SetBackgroundMode(0);

  ERAPI_LoadBackgroundSystem(2, BG_FOREGROUND);
  ERAPI_SetBackgroundOffset(2, 0, -64);
  ERAPI_LoadBackgroundSystem(3, BG_BACKGROUND);
  ERAPI_SetBackgroundAutoScroll(3, 10, 0);
  ERAPI_PaletteBackgroundSet(palette, 0, 0, 3);

  topRegion = ERAPI_CreateRegion(0, 0, 4, 2, 20, 5);
  cardDataRegion = ERAPI_CreateRegion(0, 0, 2, 7, 26, 4);
  bottomRegion = ERAPI_CreateRegion(0, 0, 0, 17, 17, 3);
  DrawText(topRegion, 40, 8, TEXT_TITLE);

  DrawText(topRegion, 48, 32, TEXT_COMPANY);

  ERAPI_PlaySoundSystem(MUSIC_TRACK);

  ERAPI_FadeIn(30);
  waitForStart();
  ERAPI_FadeOut(30);

  ERAPI_SetBackgroundOffset(2, 0, -96);

  ERAPI_ClearRegion(topRegion);
  ERAPI_ClearRegion(bottomRegion);
  ERAPI_SetTextColor(cardDataRegion, 1, 2);
  ERAPI_SetRegionColor(cardDataRegion, 2);
  ERAPI_ClearRegion(cardDataRegion);
  DrawText(topRegion, 52, 10, TEXT_SCAN_A_CARD);
  DrawText(topRegion, 4, 22, TEXT_INFO_BELOW);

  ERAPI_SetRegionColor(bottomRegion, 2);
  ERAPI_ClearRegion(bottomRegion);

  ERAPI_SetTextColor(bottomRegion, 1, 2);
  DrawText(bottomRegion, 6, 4, TEXT_A_BUTTON);
  DrawText(bottomRegion, 6, 12, TEXT_LR_BUTTON);

  ERAPI_FadeIn(30);

  while (1) {
    // read buttons
    key = ERAPI_GetKeyStateSticky();

    if (key & ERAPI_KEY_R) {
      ERAPI_SoundResume(MUSIC_TRACK);
      musicState = 1;
    } else if (key & ERAPI_KEY_L) {
      ERAPI_SoundPause(MUSIC_TRACK);
      musicState = 0;
    } else if (key & ERAPI_KEY_A) {
      ERAPI_SoundPause(MUSIC_TRACK);
      ERAPI_ClearRegion(cardDataRegion);
      DrawText(cardDataRegion, 24, 8, TEXT_SCAN_A_CARD_DASHED);
      ERAPI_PlaySoundSystem(SFX_SCAN_OPEN);
      ERAPI_RenderFrame(15);

      memclear(cardData, MAX_DATA_LEN);
      cardScanResult = ERAPI_ScanDotCode(cardDataPointer);
      if (cardScanResult == SCAN_REGION_ERROR) {
        showCardInfo(cardDataRegion, 1);
        ERAPI_PlaySoundSystem(SFX_REGION_ERROR);
      } else if (cardScanResult == SCAN_READ_ERROR) {
        ERAPI_PlaySoundSystem(SFX_ERR_FAST);
        ERAPI_ClearRegion(cardDataRegion);
        DrawText(cardDataRegion, 24, 8, TEXT_READ_ERROR);

      } else if (cardScanResult == SCAN_TIMEOUT) {
        ERAPI_PlaySoundSystem(SFX_TIMEOUT);
        ERAPI_ClearRegion(cardDataRegion);
        DrawText(cardDataRegion, 24, 8, TEXT_TIMED_OUT);

      } else if (cardScanResult == SCAN_SUCCESS) {
        showCardInfo(cardDataRegion, 0);
        if (lastChecksum == currentChecksum) {
          ERAPI_PlaySoundSystem(SFX_SUCCESS_DINDONG);
        } else {
          ERAPI_PlaySoundSystem(SFX_SUCCESS);
        }
      } else if (cardScanResult == SCAN_USER_CANCEL) {
        ERAPI_ClearRegion(cardDataRegion);
        ERAPI_PlaySoundSystem(SFX_SCAN_CLOSE);
      }  // TODO: Other else?
      if (musicState) {
        ERAPI_SoundResume(MUSIC_TRACK);
      }
    }

    ERAPI_RenderFrame(1);
  }
}
