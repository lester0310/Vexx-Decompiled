// Vexx (GJXP51): enemies_wallclimber_dialog_countdown
// Range: 0x801E6E30 - 0x801EB91C, 42 functions. Three subjects: the clock on the screen (CCountdownDisplay), the hands of the player on
// a wall (CWallClimber) and on a ledge. Built with -mps-float.
#include "game/countdown_display.hpp"

extern "C" {
// 0x801E6E30 (24 bytes)
void SlideIn__17CDialogBackground(CDialogBackground* self) {
    self->isShown = 1;
    self->time = 1e+30f;
}

// 0x801E6E48 (16 bytes)
void fn_801E6E48(CDialogBackground* self) {
    self->time = 0.0f;
}

// 0x801E6E58 (216 bytes)
void fn_801E6E58(CSlide* self, float dt) {
    self->time += dt;
    switch (self->state) {
    case 0:
        break;
    case 1:
        if (self->time >= self->timeIn) {
            self->state = 2;
            self->part = 1.0f;
            self->time = 0.0f;
        } else {
            self->part = self->time / self->timeIn;
        }
        break;
    case 2:
        if (self->time >= self->timeToStay) {
            self->state = 3;
            self->part = 1.0f;
            self->time = 0.0f;
        }
        break;
    case 3:
        if (self->time >= self->timeOut) {
            self->state = 0;
            self->part = 0.0f;
            self->time = 0.0f;
        } else {
            self->part = 1.0f - self->time / self->timeOut;
        }
        break;
    }
}

// 0x801E6F30 (1056 bytes)
CCountdownDisplay* fn_801E6F30(CCountdownDisplay* self, float startTime, const char* name, CActor* owner, float rate, const char* file, CSoundInfo* sound) {
    __ct__6CActorFv_800BA1C4(self);
    self->table = lbl_802D0810;
    self->format.Init();
    self->name.Init();
    __t8safe_ptr1Z6CActor(&self->owner);
    self->sprite = 0;
    bool countsDown = rate > 0.0f;
    self->slide.Init();
    self->name = name;
    self->startTime = startTime;
    if (countsDown)
        self->time = startTime;
    else
        self->time = 0.0f;
    self->owner.Link(owner);
    self->rate = rate;
    self->sound = sound;
    self->isPaused = 0;
    self->state = 0;
    self->isInGhostShip = 0;
    self->shown = -1;
    self->pulse = self->alpha = 0.0f;
    fn_801E8468(self);
    self->Actor()->pad92[23] = 2;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    if (file && *file) {
        CScreenSprite* sprite = new CScreenSprite(1);
        delete self->sprite;
        self->sprite = sprite;
        if (sprite->Load(0, file)) {
            self->sprite->index = 0;
            self->sprite->align = 0;
            self->sprite->inCamera = 0;
            self->sprite->SetScale(1.25f, 1.2f);
            int width, height;
            self->sprite->GetSize(width, height);
            float partX = (float)width * 1.25f / 640.0f;
            float partY = (float)height * 1.2f / 480.0f;
            self->slide.from.Set(partX + 1.0f + 0.02f, 0.92f - partY);
            self->slide.to.x = 1.0f - partX;
            self->slide.to.y = self->slide.from.y;
        }
        self->slide.Show();
    }
    CFont* font = _g_Game->fonts->fonts[1];
    self->digitWidth = fn_800B2A1C(font, "3");
    self->pointWidth = fn_800B2A1C(font, ".");
    fn_800D6450(self, 112);
    return self;
}
}

extern const char lbl_80287354[] = "inside_ghost_ship";

extern "C" {
// 0x801E7350 (516 bytes)
void fn_801E7350(CCountdownDisplay* self, float dt) {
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
void fn_801E7924(CCountdownDisplay* self, const char* string) {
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
            fn_800B2334(font, text, params);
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
            fn_800B2334(font, text, params);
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
            fn_800B2334(font, text, params);
            x -= c == ':' ? colonStep * 0.5f : 0.0f;
        }
    }
}

// 0x801E7D68 (276 bytes)
void fn_801E7D68(CCountdownDisplay* self) {
    if (self->HasSprite()) {
        const CSlide& slide = self->slide;
        float x = slide.X();
        float y = slide.Y();
        self->sprite->SetPosition(x, y);
        fn_80130224(self->sprite, 1.0f);
    }
}

// Tells the owner and the level script that the time is over. The owner may change the time; then the clock goes on.
inline void EndCountdown(CCountdownDisplay* self) {
    float time = self->time;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Countdown '%s' expired", self->name.data);
    if (self->owner.IsSet())
        self->owner->HandleEvent(49, 0, self->name.data);
    if (self->time == time)
        self->state = 2;
}
inline void EndCountup(CCountdownDisplay* self) {
    float time = self->time;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Countup '%s' expired", self->name.data);
    if (self->owner.IsSet())
        self->owner->HandleEvent(49, 0, self->name.data);
    if (self->time == time)
        self->state = 2;
}

// 0x801E7E7C (376 bytes)
void fn_801E7E7C(CCountdownDisplay* self, float time) {
    bool countsDown = self->CountsDown();
    self->time = time;
    if (countsDown) {
        if (self->time <= 0.0f) {
            self->time = 0.0f;
            EndCountdown(self);
        }
    } else if (self->startTime > 0.0f && self->time >= self->startTime) {
        self->time = self->startTime;
        EndCountup(self);
    }
}

// 0x801E7FF4 (252 bytes)
void fn_801E7FF4(CCountdownDisplay* self, int flags) {
    self->table = lbl_802D0810;
    RemoveFromList(self);
    delete self->sprite;
    destroyRef(&self->owner, 2);
    self->name.Free();
    __dt__6CActorFv(self, flags);
}

// 0x801E80F0 (80 bytes)
void fn_801E80F0(CCountdownDisplay* self) {
    self->isInGhostShip = x_strstr__FPCcT0(*reinterpret_cast<const char**>(reinterpret_cast<char*>(self->level) + 44), lbl_80287354) != 0;
}

// 0x801E8140 (244 bytes)
void fn_801E8140(CCountdownDisplay* self, float dt) {
    if (!self->isPaused && self->state == 1) {
        bool countsDown = self->CountsDown();
        self->time -= dt * self->rate;
        if (countsDown && self->time < 0.0f) {
            self->time = 0.0f;
            fn_801E8308(self);
        } else if (!countsDown && self->startTime > 0.0f && self->time > self->startTime) {
            self->time = self->startTime;
            fn_801E83B8(self);
        }
    }
    if (self->HasSprite())
        fn_801E6E58(&self->slide, dt);
    fn_801E7350(self, dt);
}

// 0x801E8234 (212 bytes)
void sym_CCountdownDisplay_Render(CCountdownDisplay* self) {
    char text[24];
    fn_801E7D68(self);
    int number = sym_CCountdownDisplay_BuildText(self, text);
    if (number != self->shown) {
        self->shown = number;
        self->pulse = 0.1f;
        if (!self->isInGhostShip && self->sound && self->sound->number >= 0 && self->state == 1) {
            fn_800D4410(self, self->sound, 0);
            fn_80082190(self->sounds, self->sound, -1, 0);
            fn_80080E28(self->sounds, self->sound, 0);
        }
    }
    if (self->alpha > 0.0f)
        fn_801E7924(self, text);
}

// 0x801E8308 (176 bytes)
void fn_801E8308(CCountdownDisplay* self) {
    EndCountdown(self);
}

// 0x801E83B8 (176 bytes)
void fn_801E83B8(CCountdownDisplay* self) {
    EndCountup(self);
}

// 0x801E8468 (88 bytes)
void fn_801E8468(CCountdownDisplay* self) {
    if (!lbl_802A7E28)
        lbl_802A7E28 = new CCountdownList(Allocator());
    lbl_802A7E28->Add(self);
}

// 0x801E84C0 (156 bytes)
CCountdownDisplay* fn_801E84C0(const char* name, const CLevel* level) {
    CCountdownDisplay* found = 0;
    if (lbl_802A7E28) {
        for (CCountdownDisplay** item = lbl_802A7E28->first; !found && item != lbl_802A7E28->last; ++item) {
            CCountdownDisplay* display = *item;
            if (display->level == level && x_stricmp__FPCcT0(name, display->name.data) == 0)
                found = display;
        }
    }
    return found;
}

void fn_801E8638(CCountdownDisplay*);
// 0x801E855C (220 bytes)
void fn_801E855C(const char* name, const CLevel* level) {
    if (lbl_802A7E28) {
        CCountdownDisplay** item = lbl_802A7E28->first;
        const bool all = name == 0;
        while (item != lbl_802A7E28->last) {
            CCountdownDisplay* display = *item;
            bool wanted = false;
            if (display->level == level && (all || x_stricmp__FPCcT0(name, display->name.data) == 0))
                wanted = true;
            if (wanted) {
                display->state = 2;
                item = lbl_802A7E28->Erase(item);
            } else {
                ++item;
            }
        }
        fn_801E8638(0);
    }
}

// 0x801E8638 (140 bytes)
void fn_801E8638(CCountdownDisplay* self) {
    RemoveFromList(self);
}

// 0x801E86C4 (8 bytes)
void fn_801E86C4(CCountdownDisplay* self, float startTime) {
    self->startTime = startTime;
}

// 0x801E86CC (8 bytes)
void fn_801E86CC(CCountdownDisplay* self, int isPaused) {
    self->isPaused = isPaused;
}

// 0x801E86D4 (268 bytes)
void sym_CWallClimber_SetCollision(CWallClimber* self, const CCollision& hit) {
    self->actor.Link(hit.target);
    if (self->actor.IsSet()) {
        self->position = self->actor->LocalPosition(hit.touchPoint);
        self->normal = self->actor->UnscaledLocalDirection(hit.normal);
        self->faceNormal = self->actor->UnscaledLocalDirection(hit.FaceNormal());
    }
}

// 0x801E87E0 (364 bytes)
int fn_801E87E0(const CWallClimber* self, const CCollision& hit, const vector3* normal, const vector3* direction) {
    vector3 hitNormal = hit.normal;
    int result = 0;
    if (hit.face && self->CanHold(hit) && hit.edge < 0 && hit.corner < 0) {
        if (normal) {
            bool isForward = hitNormal.Dot(*direction) < 0.0f;
            result = normal->Dot(hitNormal) >= -(isForward ? self->forwardLimit : self->backwardLimit);
        } else {
            result = 1;
        }
    }
    return result;
}

// 0x801E894C (840 bytes)
int fn_801E894C(const CWallClimber* self, CCollision& found, const vector3& position, const vector3& normal, const vector3& direction) {
    int result = 0;
    CSpaceProbe probe(self->level, self->radius, self->mask, vector3(1.0f, 0.0f, 0.0f), vector3(0.0f, 1.0f, 0.0f), vector3(0.0f, 0.0f, 1.0f));
    probe.position = position;
    if (probe.MoveBy(normal * (-self->radius * 2.5f))) {
        vector3 side = direction;
        float length = side.Length();
        if (!(length > 0.0f)) {
            side = normal.Cross(lbl_8031ECF4);
            length = side.Length();
        }
        if (length > 0.0f)
            side *= -1.0f / length;
        if (probe.MoveAlong(side, self->radius * 4.0f)) {
            result = 0;
        } else if (fn_801E87E0(self, probe.collision, &normal, &direction)) {
            result = 1;
            found = probe.collision;
        }
    } else if (fn_801E87E0(self, probe.collision, &normal, &direction)) {
        result = 1;
        found = probe.collision;
    }
    return result;
}

// 0x801E8C94 (1572 bytes)
int fn_801E8C94(CWallClimber* self, float right, float up, const vector3& upDirection) {
    int result = 0;
    if (right == 0.0f && up == 0.0f) {
        result = 1;
    } else if (self->isActive) {
        vector3 position = self->Position();
        vector3 normal = self->Normal();
        vector3 wallUp = upDirection - normal * upDirection.Dot(normal);
        wallUp.Normalize();
        vector3 wallSide = wallUp.Cross(normal);
        CSpaceProbe probe(self->level, self->radius, self->mask, vector3(1.0f, 0.0f, 0.0f), vector3(0.0f, 1.0f, 0.0f), vector3(0.0f, 0.0f, 1.0f));
        vector3 step = wallSide * right;
        {
            vector3 away = normal * 0.01f;
            vector3 rise = wallUp * up;
            step += rise;
            step += away;
        }
        probe.PutAt(position);
        probe.WarpBy(normal * (self->radius * 1.05f));
        if (probe.MoveBy(step)) {
            CCollision hit;
            if (fn_801E894C(self, hit, probe.position, normal, step)) {
                result = 1;
                sym_CWallClimber_SetCollision(self, hit);
            } else {
                vector3 ahead = step;
                ahead.Normalize();
                if (probe.MoveAlong(ahead, self->radius * 3.0f)) {
                    if (fn_801E894C(self, hit, probe.position, normal, step)) {
                        result = 1;
                        sym_CWallClimber_SetCollision(self, hit);
                    }
                } else if (fn_801E87E0(self, probe.collision, &normal, &step)) {
                    result = 1;
                    sym_CWallClimber_SetCollision(self, probe.collision);
                }
            }
        } else if (fn_801E87E0(self, probe.collision, &normal, &step)) {
            result = 1;
            sym_CWallClimber_SetCollision(self, probe.collision);
        } else if (probe.collision.fraction >= 0.05f) {
            vector3 place = probe.Position() + step * probe.collision.fraction * 0.95f;
            CCollision hit;
            if (fn_801E894C(self, hit, place, normal, step)) {
                result = 1;
                sym_CWallClimber_SetCollision(self, hit);
            }
        }
    }
    return result;
}

// 0x801E92B8 (64 bytes)
void fn_801E92B8(int isStart, int priority) {
    if (priority != 65535)
        return;
    if (isStart == 0)
        return;
    lbl_8031ECF4.x = 0.0f;
    lbl_8031ECF4.y = 1.0f;
    lbl_8031ECF4.z = 0.0f;
}

// 0x801E92F8 (148 bytes)
vector3 sym_CWallClimber_Normal(const CWallClimber* self) {
    vector3 v = self->normal;
    if (self->actor.IsSet())
        self->actor->GetUnscaledWorldDirection(v);
    return v;
}

// 0x801E938C (148 bytes)
vector3 sym_CWallClimber_FaceNormal(const CWallClimber* self) {
    vector3 v = self->faceNormal;
    if (self->actor.IsSet())
        self->actor->GetUnscaledWorldDirection(v);
    return v;
}

// 0x801E9420 (148 bytes)
vector3 sym_CWallClimber_Position(const CWallClimber* self) {
    vector3 v = self->position;
    if (self->actor.IsSet())
        self->actor->GetWorldPosition(v);
    return v;
}

// 0x801E94B4 (472 bytes)
CWallClimber* fn_801E94B4(CWallClimber* self, const CLevel* level, float radius, float a, float b, float forward, float backward, int mask, int materialKinds, int faceKinds) {
    self->level = level;
    __t8safe_ptr1Z6CActor(&self->actor);
    self->radius = radius;
    self->isActive = 0;
    self->mask = mask;
    self->materialKinds = materialKinds;
    self->faceKinds = faceKinds;
    self->value24 = Loosen(a);
    self->value28 = Loosen(b);
    self->forwardLimit = Loosen(forward);
    self->backwardLimit = Loosen(backward);
    return self;
}

// 0x801E968C (96 bytes)
int fn_801E968C(CWallClimber* self, const CCollision& hit) {
    self->isActive = 0;
    if (fn_801E87E0(self, hit, 0, 0) != 0) {
        self->isActive = 1;
        sym_CWallClimber_SetCollision(self, hit);
    }
    return self->isActive;
}

// 0x801E96EC (44 bytes)
void fn_801E96EC() {
    fn_801E92B8(1, 65535);
}

// 0x801E9718 (620 bytes)
int fn_801E9718(CClimberProbe* self) {
    vector3 offset(0.0f, self->reach, 0.0f);
    self->isAbove = self->actor->level->FindClosestBlockingCollisionFromSphere(self->above, self->actor, 3, self->step, offset, self->radius)
        && ((self->above.Material() && (self->above.Material()->kinds & 4)) || (self->above.face && (self->above.face->kinds & 8)));
    offset.Set(0.0f, 0.0f, -self->reach);
    offset = self->actor->ToLocal().Turn(offset);
    self->isBehind = self->actor->level->FindClosestBlockingCollisionFromSphere(self->behind, self->actor, 3, self->step, offset, self->radius)
        && ((self->behind.Material() && (self->behind.Material()->kinds & 1)) || (self->behind.face && (self->behind.face->kinds & 4)));
    if (self->isAbove)
        self->pointAbove = self->above.touchPoint;
    if (self->isBehind)
        self->pointBehind = self->behind.touchPoint;
    return self->isAbove | self->isBehind;
}

// 0x801E9984 (384 bytes)
int fn_801E9984(LedgeHands* self, int side) {
    const float reach = 0.3f;
    vector3 point = self->player->Position();
    vector3 way;
    side == 0 ? point.MoveScaled(way, self->player->LeftwardInWorld(), reach)
              : point.MoveScaled(way, self->player->RightwardInWorld(), reach);
    point.y += reach;
    way.SetScaled(self->player->ForwardInWorld(), 0.5f);
    return fn_801E9B04(self, side, point, way);
}

// 0x801E9B04 (872 bytes)
int fn_801E9B04(LedgeHands* self, int side, vector3 start, vector3 step) {
    CCollision hit;
    int result = 0;
    const float radius = 0.1f;
    if (self->player->level->FindClosestBlockingCollisionFromSphere(hit, self->player, 3, start, step, radius) == 1) {
        start = hit.TouchPoint();
        const float height = 0.3f;
        const float inside = -0.02f;
        const float flat = 0.2f;
        vector3 toward(0.0f, 0.0f, 1.0f);
        float angle = hit.FaceNormal().Heading();
        bool isLedge = false;
        toward.RotateY(angle);
        start += toward * inside;
        start.y += height;
        step.Set(0.0f, -0.5f, 0.0f);
        if (self->player->level->FindClosestBlockingCollisionFromSphere(hit, self->player, 3, start, step, radius) && hit.FaceNormal().y > flat) {
            if ((hit.Material() && (hit.Material()->kinds & 2)) || (hit.face && (hit.face->kinds & 2)))
                isLedge = true;
        }
        if (isLedge) {
            self->actors[side] = hit.Target();
            self->part = hit.Part();
            self->Place(side, angle, hit.TouchPoint());
            result = 1;
        }
    }
    return result;
}

// 0x801E9E6C (824 bytes)
int fn_801E9E6C(LedgeHands* self) {
    int result = 0;
    const float below = -0.4f;
    const float flat = 0.2f;
    CCollision hit;
    vector3 leftPoint = self->WorldPoint(0);
    leftPoint.y += flat;
    vector3 leftStep(0.0f, below, 0.0f);
    if (self->player->level->FindClosestBlockingCollisionFromSphere(hit, self->player, 3, leftPoint, leftStep, 0.1f)
        && ((hit.Material() && (hit.Material()->kinds & 2)) || (hit.face && (hit.face->kinds & 2)))
        && hit.FaceNormal().y > flat) {
        vector3 rightPoint = self->WorldPoint(1);
        rightPoint.y += flat;
        vector3 rightStep(0.0f, below, 0.0f);
        if (self->player->level->FindClosestBlockingCollisionFromSphere(hit, self->player, 3, rightPoint, rightStep, 0.1f)
            && ((hit.Material() && (hit.Material()->kinds & 2)) || (hit.face && (hit.face->kinds & 2)))
            && hit.FaceNormal().y > flat)
            result = 1;
    }
    return result;
}

// 0x801EA1A4 (3288 bytes)
int fn_801EA1A4(LedgeHands* self, int side, float distance) {
    const float turnLimit = 1.3962634f;
    const float shortest = 0.4f;
    vector3 step;
    vector3 point = self->WorldPoint(side);
    float angle = self->WorldAngle(side);
    int result = 0;
    vector3 between = self->WorldPoint(0) - self->WorldPoint(1);
    float oldLength = between.Length();
    step.Set(distance, 0.0f, 0.0f);
    step.RotateY(angle);
    self->SetWorldPoint(side, point + step);
    between = self->WorldPoint(0) - self->WorldPoint(1);
    between.Length();
    int isCloser = 1;
    if (side == 1) {
        if (distance > 0.0f)
            isCloser = 0;
    } else {
        if (distance < 0.0f)
            isCloser = 0;
    }
    vector3 toPlayer = self->player->Position() - self->WorldPoint(side);
    if (toPlayer.Length() < 1.0f) {
        if (fn_801EB168(self, side)) {
            if (Absolute(x_MinAngleDiff__Fff(angle, self->WorldAngle(side))) < turnLimit || oldLength < shortest || isCloser)
                result = 1;
            else
                Print__7CDebugIFiPCce(&lbl_80309C01, 0, "Ok\n");
        }
    } else {
        vector3 before = self->player->Position() - point;
        if (before.Length() > toPlayer.Length()) {
            if (fn_801EB168(self, side)) {
                if (Absolute(x_MinAngleDiff__Fff(angle, self->WorldAngle(side))) < turnLimit || oldLength < shortest || isCloser)
                    result = 1;
                else
                    Print__7CDebugIFiPCce(&lbl_80309C01, 0, "Ok\n");
            }
        }
        }
    if (result) {
        vector3 place = point + step;
        vector3 way = place - self->player->Position();
        way = self->player->ToLocal().Turn(way);
        if (side == 0) {
            if (way.x > -0.05f)
                result = 0;
        } else {
            if (way.x < 0.05f)
                result = 0;
        }
    }
    if (!result) {
        self->SetWorldPoint(side, point);
        self->SetWorldAngle(side, angle);
    }
    return result;
}

// 0x801EAE7C (748 bytes)
int fn_801EAE7C(LedgeHands* self, const vector3& left, const vector3& right) {
    self->actors[1] = self->actors[0] = self->player;
    vector3 way;
    way.z = right.z - left.z;
    way.x = right.x - left.x;
    way.y = right.y - left.y;
    float angle = way.Heading() - 1.5707964f;
    self->SetWorldAngle(0, angle);
    self->angles[1] = self->angles[0];
    self->SetWorldPoint(0, left);
    self->SetWorldPoint(1, right);
    return fn_801EB168(self, 0) && fn_801EB168(self, 1);
}

// 0x801EB168 (1812 bytes)
int fn_801EB168(LedgeHands* self, int side) {
    int result = 1;
    const float below = -0.1f;
    const float back = -0.15f;
    vector3 start, step;
    start = self->WorldPoint(side);
    step.Set(0.0f, 0.0f, back);
    step.RotateY(self->WorldAngle(side));
    start -= step;
    start.y += below;
            if (!fn_801E9B04(self, side, start, step)) {
        start = self->WorldPoint(side);
        step.Set(0.0f, 0.0f, back);
        step.RotateY(self->WorldAngle(side) + 1.134464f);
        start -= step;
        start.y += below;
        step *= 4.0f;
        if (!fn_801E9B04(self, side, start, step)) {
            start = self->WorldPoint(side);
            step.Set(0.0f, 0.0f, back);
            step.RotateY(self->WorldAngle(side) - 1.134464f);
            start -= step;
            start.y += below;
            step *= 4.0f;
            if (!fn_801E9B04(self, side, start, step))
                result = 0;
        }
    }
    return result;
}

// 0x801EB87C (40 bytes)
void fn_801EB87C(int isStart, int priority) {
    if (priority != 65535)
        return;
    if (isStart == 0)
        return;
    lbl_8031ED04 = 0;
}

// 0x801EB8A4 (88 bytes)
int fn_801EB8A4(LedgeHands* self) {
    return fn_801E9984(self, 0) && fn_801E9984(self, 1);
}

// 0x801EB8FC (32 bytes)
void fn_801EB8FC() {
    fn_801EB87C(1, 65535);
}
}
