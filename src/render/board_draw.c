// src/render/board_draw.c — Board grid drawing with fog behavior
#include "render/board_draw.h"

#include "core/colors.h"
#include "core/constants.h"
#include "logic/fog.h"
#include "logic/items.h"
#include "raylib.h"
#include "render/card_draw.h"

#define CARD_GAP 8.0f
#define HIGHLIGHT_PAD 4.0f

void drawBoard(
  const ResourceManager *res,
  const Board *board,
  int currentRow,
  float x,
  float y,
  const CardArray *items,
  int hoveredCol,
  bool hoverValid
) {
  int nbRowsHidden = getNbRowsHidden(items);
  int totalRows = board->count;
  float slotW = (float)CARD_WIDTH;
  float slotH = (float)CARD_HEIGHT;

  for (int row = 0; row < totalRows; ++row) {
    if (!rowVisible(row, currentRow)) {
      continue;
    }

    bool fogged = rowFog(row, currentRow, nbRowsHidden);
    bool isActive = (row == currentRow);
    float rowY = y + (float)(row - currentRow) * (float)ROW_HEIGHT;

    // Active row highlight
    if (isActive) {
      float totalW = SLOTS_PER_ROW * slotW + (SLOTS_PER_ROW - 1) * CARD_GAP;
      DrawRectangleRec(
        (Rectangle){
          x - HIGHLIGHT_PAD,
          rowY - HIGHLIGHT_PAD,
          totalW + HIGHLIGHT_PAD * 2,
          slotH + HIGHLIGHT_PAD * 2
        },
        Fade(COLOR_GOLD_BG, 0.3f)
      );
    }

    int cols = board->rows[row].count;
    for (int col = 0; col < cols; ++col) {
      const CardSlot *slot = &board->rows[row].items[col];
      float cardX = x + col * (slotW + CARD_GAP);

      if (slot->consumed) {
        DrawRectangleRec((Rectangle){cardX, rowY, slotW, slotH}, Fade(COLOR_DARK_BG, 0.5f));
      } else {
        drawCard(res, &slot->card, cardX, rowY, slotW, slotH, !fogged, 1.0f);
      }

      // Orange drop highlight on hovered slot
      if (isActive && col == hoveredCol && hoverValid && !slot->consumed) {
        DrawRectangleRec((Rectangle){cardX, rowY, slotW, slotH}, Fade(COLOR_DROP_HIGHLIGHT, 0.25f));
      }
    }
  }
}