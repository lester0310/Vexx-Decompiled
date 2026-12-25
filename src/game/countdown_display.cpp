// Vexx (GJXP51) - Countdown display: update, text and drawing
// Range: 0x801E7350 - 0x801E7E7C (2860 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80287368-0x80287428, so the constants must stay literals.
#include "game/countdown_display.hpp"

extern "C" {
// 0x801E7350 (516 bytes)
void UpdateState__17CCountdownDisplayFf(CCountdownDisplay* self, float dt) {
    switch (self->state) {
    case 0:
        if (self->HasSprite() && self->slide.state <= 0)
            self->slide.Show();
        if (!self->sprite || self->slide.state == 2) {
            self->alpha += dt / 0.3f;
            if (self->alpha >= 1.0f) {
                self->alpha = 1.0f;
                self->state = 1;
            }
        }
        break;
    case 1:
        self->pulse -= dt;
        break;
    case 2:
        if (self->alpha > 0.0f) {
            self->alpha -= dt / 0.3f;
            if (self->alpha <= 0.0f)
                self->alpha = 0.0f;
        } else if (!self->sprite || self->slide.state == 0) {
            self->Actor()->Die();
        } else if (self->slide.state != 3) {
            self->slide.Hide();
        }
        break;
    }
}

// 0x801E7554 (976 bytes)
int sym_CCountdownDisplay_BuildText(CCountdownDisplay* self, char* text) {
    char* out = text;
    int number;
    switch (self->format.decimals) {
    case 0:
        number = (int)(self->time + 0.99f);
        break;
    case 1:
        number = (int)(self->time * 10.0f + 0.5f) / 10;
        break;
    case 2:
        number = (int)(self->time * 100.0f + 0.5f) / 100;
        break;
    default:
        number = (int)(self->time * 1000.0f + 0.5f) / 1000;
        break;
    }
    if (self->format.hasMinutes) {
        int minutes = number / 60;
        number -= minutes * 60;
        if (self->format.hasZeros) {
            switch (self->format.digits) {
            case 0:
            case 1:
            case 2:
            case 3:
                out += x_sprintf__FPcPCce(out, "%i:%02i", minutes, number);
                break;
            default:
                out += x_sprintf__FPcPCce(out, "%02i:%02i", minutes, number);
                break;
            }
        } else {
            switch (self->format.digits) {
            case 0:
            case 1:
            case 2:
            case 3:
                out += x_sprintf__FPcPCce(out, "%i:%02i", minutes, number);
                break;
            default:
                out += x_sprintf__FPcPCce(out, "%2i:%02i", minutes, number);
                break;
            }
        }
    } else if (self->format.hasZeros) {
        switch (self->format.digits) {
        case 0:
        case 1:
            out += x_sprintf__FPcPCce(out, "%i", number);
            break;
        case 2:
            out += x_sprintf__FPcPCce(out, "%02i", number);
            break;
        case 3:
            out += x_sprintf__FPcPCce(out, "%03i", number);
            break;
        default:
            out += x_sprintf__FPcPCce(out, "%04i", number);
            break;
        }
    } else {
        switch (self->format.digits) {
        case 0:
        case 1:
            out += x_sprintf__FPcPCce(out, "%i", number);
            break;
        case 2:
            out += x_sprintf__FPcPCce(out, "%2i", number);
            break;
        case 3:
            out += x_sprintf__FPcPCce(out, "%3i", number);
            break;
        default:
            out += x_sprintf__FPcPCce(out, "%4i", number);
            break;
        }
    }
    *out = 0;
    if (self->format.decimals > 0 && x_strlen__FPCc(text) <= 2) {
        *out++ = '.';
        float rest = self->time - (float)number;
        for (int i = self->format.decimals; i > 0; i--) {
            rest *= 10.0f;
            int digit = (int)rest;
            rest -= (float)digit;
            out += x_sprintf__FPcPCce(out, "%i", digit);
        }
    }
    *out = 0;
    return number;
}

// 0x801E7924 (1092 bytes)
void RenderText__17CCountdownDisplayFPCc(CCountdownDisplay* self, const char* string) {
    CFont* font = _g_Game->fonts->fonts[1];
    const char* point = x_strchr__FPCcc(string, '.');
    bool hasPoint = IsFound(point);
    const char* end = string + x_strlen__FPCc(string);
    const char* split = hasPoint ? point : end;
    float scale;
    if (self->pulse <= 0.0f)
        scale = 1.0f;
    else
        scale = x_sin__Ff(self->pulse / 0.1f * 3.1415927f) * 0.05f + 1.0f;
    float width = ScreenWidth__5CGameCFv(_g_Game);
    float height = ScreenHeight__5CGameCFv(_g_Game);
    float scaleX = width * 1.8f / 640.0f * scale;
    float scaleY = height * 2.2f / 480.0f * scale;
    float shadowX = scaleX + scaleX;
    float shadowY = scaleY + scaleY;
    float digitStep = self->digitWidth * scaleX * 0.7f;
    float pointStep;
    if (hasPoint)
        pointStep = self->pointWidth * scaleX * 0.5f;
    else
        pointStep = 0.0f;
    float colonStep = self->pointWidth * 0.7f * scaleX;
    float top = height * 0.9f - font->metrics->lineHeight * scaleY;
    CTextParams params;
    params.font = self->level;
    params.scaleX = scaleX;
    params.scaleY = scaleY;
    for (int pass = 1; pass <= 2; pass++) {
        char text[2];
        text[1] = 0;
        float x = width * 0.9f;
        params.color = pass == 1 ? Color(0, 0, 0) : Color(255, 255, 255);
        params.color.a = (unsigned char)(self->alpha * 255.99f);
        const char* p;
        for (p = end - 1; p > split; p--) {
            char c = *p;
            text[0] = c;
            x -= c != ':' ? digitStep : colonStep;
            params.x = x;
            params.y = top;
            if (pass == 1) {
                params.x = x + shadowX;
                params.y = top + shadowY;
            }
            PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, params);
            x -= c == ':' ? colonStep * 0.5f : 0.0f;
        }
        if (hasPoint) {
            text[0] = '.';
            x -= pointStep;
            params.x = x;
            params.y = top;
            if (pass == 1) {
                params.x = x + shadowX;
                params.y = top + shadowY;
            }
            PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, params);
            x -= pointStep * 0.2f;
        }
        for (p = split - 1; p >= string; p--) {
            char c = *p;
            text[0] = c;
            x -= c != ':' ? digitStep : colonStep;
            params.x = x;
            params.y = top;
            if (pass == 1) {
                params.x = x + shadowX;
                params.y = top + shadowY;
            }
            PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, params);
            x -= c == ':' ? colonStep * 0.5f : 0.0f;
        }
    }
}

// 0x801E7D68 (276 bytes)
void RenderSprite__17CCountdownDisplayFv(CCountdownDisplay* self) {
    if (self->HasSprite()) {
        const CSlide& slide = self->slide;
        float x = slide.X();
        float y = slide.Y();
        self->sprite->SetPosition(x, y);
        DrawTexture__13CScreenSpriteFf(self->sprite, 1.0f);
    }
}

// Tells the owner and the level script that the time is over. The owner may change the time; then the clock goes on.
}
