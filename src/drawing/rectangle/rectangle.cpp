#include "rectangle.hpp"

void Shirag::Drawing::drawRectWithOutline(Rectangle& Rect, float LineThickness, Color RectColor, Color OutlineColor) {
    DrawRectangleRec(Rect, RectColor);
    DrawRectangleLinesEx(Rect, LineThickness, OutlineColor);
}