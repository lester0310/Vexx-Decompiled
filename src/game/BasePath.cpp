// Vexx (GJXP51) - the paths of a level
// INFERRED: the file name, from the class.
// Range: 0x8007709C - 0x800796C4. Owns .rodata 0x80260FF8 - 0x80261220.
#include "game/scene_paths_physics_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80260FB0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80260FDC[] = "OS HALTED in DebugHalt()\n";
}

extern "C" {
inline void PropertyFound(Parser* parser) { parser->Message456(""); }

void CalculateSplineCoefficients__9CBasePathCFv(const Path* self) {
    int count = self->nodes.size();
    for (int i = 0; i < count; ++i) {
        CPathNode* node = self->nodes[i];
        CPathNode* next;
        if (i + 1 < count)
            next = self->nodes[i + 1];
        else if (self->type == 2)
            next = self->nodes[0];
        else
            next = node;
        float leaveBefore = (1.0f - node->tension) * (1.0f + node->continuity) * (1.0f + node->bias);
        float leaveAfter = (1.0f - node->tension) * (1.0f - node->continuity) * (1.0f - node->bias);
        float arriveBefore = (1.0f - next->tension) * (1.0f + next->continuity) * (1.0f - node->bias);
        float arriveAfter = (1.0f - next->tension) * (1.0f - next->continuity) * (1.0f + node->bias);
        vector3 before;
        vector3 start = *Position__9CPathNodeCFv(node);
        vector3 end = *Position__9CPathNodeCFv(next);
        vector3 after;
        if (i + 2 < count)
            after = self->NodePosition(i + 2);
        else
            after = end;
        if (self->type == 2)
            after = self->NodePosition((i + 2) % count);
        if (i > 0)
            before = self->NodePosition(i - 1);
        else
            before = start;
        if (self->type == 2) {
            int last = count - 1;
            before = self->NodePosition((i + last) % count);
        }
        vector3 leaving;
        leaving.x = (leaveBefore * (start.x - before.x) + leaveAfter * (end.x - start.x)) * 0.5f;
        leaving.y = (leaveBefore * (start.y - before.y) + leaveAfter * (end.y - start.y)) * 0.5f;
        leaving.z = (leaveBefore * (start.z - before.z) + leaveAfter * (end.z - start.z)) * 0.5f;
        vector3 arriving;
        arriving.x = (arriveBefore * (end.x - start.x) + arriveAfter * (after.x - end.x)) * 0.5f;
        arriving.y = (arriveBefore * (end.y - start.y) + arriveAfter * (after.y - end.y)) * 0.5f;
        arriving.z = (arriveBefore * (end.z - start.z) + arriveAfter * (after.z - end.z)) * 0.5f;
        CurveCoefficients(start, end, leaving, arriving, node->cubic, node->square, node->linear, node->constant);
    }
}

void CalculateTimes__9CBasePathFv(Path* self) {
    CPathNode* node = 0;
    int count = self->nodes.size();
    if (count == 0)
        return;
    float time = 0.0f;
    int i;
    for (i = 0; i < count; ++i) {
        node = self->nodes[i];
        if (i != 0)
            time += node->duration;
        node->arriveTime = time;
        float leave = time + node->pause;
        node->leaveTime = leave;
        time = leave;
    }
    if (self->type == 3) {
        time -= node->pause;
        for (i = count - 1; i >= 0; --i) {
            node = self->nodes[i];
            if (i != count - 1)
                time += self->nodes[i + 1]->duration;
            node->returnArriveTime = time;
            float leave = time + node->pause;
            node->returnLeaveTime = leave;
            time = leave;
        }
        time -= node->pause;
    }
    if (self->type == 2)
        time += self->nodes[0]->duration;
    self->length = time;
}

int GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(const Path* self, float time, vector3* position, quaternion* rotation, vector3* scale) {
    if (self->type == 1) {
        if (time >= self->length) {
            int last = self->nodes.size() - 1;
            *position = self->NodePosition(last);
            if (rotation && self->hasTurns)
                *rotation = self->NodeOrientation(last);
            if (scale && self->hasScales)
                *scale = self->NodeScale(last);
            return last;
        }
    } else
        time = x_fmod__Fff(time, self->length);
    int index = -1;
    int isReturning = 0;
    float start = 0.0f;
    float end = 0.0f;
    int count = self->nodes.size();
    int i = 0;
    if (count > 0) {
        do {
            CPathNode* node = self->nodes[i];
            CPathNode* next;
            int nextIndex;
            start = node->leaveTime;
            if (i < count - 1) {
                nextIndex = i + 1;
                next = self->nodes[nextIndex];
                end = next->arriveTime;
            } else if (self->type == 2) {
                nextIndex = 0;
                next = self->nodes[0];
                end = start + next->duration;
            } else {
                next = node;
                nextIndex = i;
                end = next->arriveTime;
            }
            if (time >= node->arriveTime && time < node->leaveTime) {
                *position = self->NodePosition(i);
                if (rotation && self->hasTurns)
                    *rotation = self->NodeOrientation(i);
                if (scale && self->hasScales)
                    *scale = self->NodeScale(i);
                return i;
            }
            if (time >= start && time < end) {
                index = i;
                break;
            }
            if (self->type == 3) {
                start = next->returnLeaveTime;
                end = node->returnArriveTime;
                if (time >= next->returnArriveTime && time < start) {
                    *position = self->NodePosition(nextIndex);
                    if (rotation && self->hasTurns)
                        *rotation = self->NodeOrientation(nextIndex);
                    if (scale && self->hasScales)
                        *scale = self->NodeScale(nextIndex);
                    return nextIndex;
                }
                if (time >= start && time < end) {
                    index = nextIndex;
                    isReturning = 1;
                    break;
                }
            }
        } while (++i < count);
    }
    if (index == -1) {
        *position = self->NodePosition(0);
        if (rotation && self->hasTurns)
            *rotation = self->NodeOrientation(0);
        if (scale && self->hasScales)
            *scale = self->NodeScale(0);
        return 0;
    }
    int nextIndex;
    if (!isReturning) {
        if (index < count - 1)
            nextIndex = index + 1;
        else if (self->type == 2)
            nextIndex = 0;
        else {
            *position = self->NodePosition(index);
            if (rotation && self->hasTurns)
                *rotation = self->NodeOrientation(index);
            if (scale && self->hasScales)
                *scale = self->NodeScale(index);
            return index;
        }
    } else {
        if (index > 0)
            nextIndex = index - 1;
        else {
            *position = self->NodePosition(index);
            if (rotation && self->hasTurns)
                *rotation = self->NodeOrientation(index);
            if (scale && self->hasScales)
                *scale = self->NodeScale(index);
            return index;
        }
    }
    CPathNode* node = self->nodes[index];
    CPathNode* next = self->nodes[nextIndex];
    CPathNode* first = node;
    float part = (time - start) / (end - start);
    if (self->type == 3 && nextIndex < index) {
        node = next;
        next = first;
        part = 1.0f - part;
    }
    if (position)
        CurvePoint(position, part, node->cubic, node->square, node->linear, node->constant);
    if (rotation && self->hasTurns) {
        quaternion from = node->orientation;
        quaternion to = Orientation(next);
        *rotation = Blend(from, to, part);
    }
    if (scale && self->hasScales) {
        vector3 change;
        change = *GetPhyVelocity__15CSimpleParticle(next) - *GetPhyVelocity__15CSimpleParticle(node);
        *scale = change * part + *GetPhyVelocity__15CSimpleParticle(node);
    }
    return index;
}

vector3 UnitTangent__9CBasePathCFf(const Path* self, float time) {
    // The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
    static int _Limiter __attribute__((aligned(8))) = 2;  // how many more times the warning appears
    CPathNode* node = 0;
    if (self->type == 1)
        time = Clamp(time, 0.0f, self->length);
    else {
        while (time < 0.0f)
            time += self->length;
        time = x_fmod__Fff(time, self->length);
    }
    int count = self->nodes.size();
    int isReturning = 0;
    CPathNode* previous = 0;
    float part = 0.0f;
    for (int i = 0; node == 0 && i < count; ++i) {
        CPathNode* current = self->nodes[i];
        int isLast = i == count - 1;
        if (time < current->arriveTime) {
            node = previous;
            part = (time - node->arriveTime) / (current->arriveTime - node->arriveTime);
        } else if (time <= current->leaveTime) {
            node = current;
            part = 0.0f;
        } else if (self->type == 2) {
            if (isLast) {
                node = current;
                part = (time - current->arriveTime) / (self->length - current->arriveTime);
            }
        } else if (self->type == 1) {
            if (isLast) {
                node = current;
                part = (time - current->arriveTime) / (self->nodes[0]->duration + current->leaveTime - current->arriveTime);
            }
        } else if (self->type == 3) {
            if (time >= current->returnLeaveTime) {
                node = previous;
                isReturning = 1;
                part = (time - node->returnArriveTime) / (current->returnArriveTime - node->returnArriveTime);
                part = 1.0f - part;
            }
        }
        previous = current;
    }
    part = Clamp(part, 0.0f, 1.0f);
    const vector3& cubic = node->cubic;
    const vector3& square = node->square;
    const vector3& linear = node->linear;
    vector3 tangent;
    tangent.x = (square.x * 2.0f * part + linear.x) + cubic.x * 3.0f * part * part;
    tangent.y = (square.y * 2.0f * part + linear.y) + cubic.y * 3.0f * part * part;
    tangent.z = (square.z * 2.0f * part + linear.z) + cubic.z * 3.0f * part * part;
    float length = x_sqrt__Ff(tangent.SquareLength());
    if (length > 0.0f)
        tangent *= 1.0f / length;
    else if (_Limiter > 0) {
        --_Limiter;
        LogWarning__5CGameFPCce(_g_Game, "Path tension/bias/cont. settings created invalid tangent");
    }
    if (isReturning)
        tangent.Negate();
    return tangent;
}

// The time of each node follows its place on the straight line from the first node to the last.
void NormalizeToUnitySeparation__9CBasePathFv(Path* self) {
    const vector3& start = self->NodePosition(0);
    const vector3& end = self->NodePosition(self->NodeCount() - 1);
    vector3 direction = end - start;
    float length = x_sqrt__Ff(direction.SquareLength());
    direction *= 1.0f / length;
    float previous = 0.0f;
    for (int i = 0; i < self->nodes.size(); ++i) {
        CPathNode* node = self->nodes[i];
        vector3 place = *Position__9CPathNodeCFv(node) - start;
        float time = Clamp(place.Dot(direction) / length, 0.0f, 1.0f);
        SetTime__9CPathNodeFf(node, Clamp(time - previous, 0.0f, 1.0f));
        previous = time;
    }
    CalculateTimes__9CBasePathFv(self);
}

void Unitize__9CBasePathFv(Path* self) {
    int i;
    int count = self->nodes.size();
    self->nodes[0]->distance = 0.0f;
    float total = 0.0f;
    for (i = 0; i < count - 1; ++i) {
        CPathNode* node = self->nodes[i];
        CPathNode* next = self->nodes[i + 1];
        float distance = 0.0f;
        vector3 position = *Position__9CPathNodeCFv(node);
        for (int step = 1; step <= 4; ++step) {
            vector3 place;
            float start = node->leaveTime;
            GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(self, start + next->duration * (step * 0.25f), &place, 0, 0);
            distance += Distance(position, place);
            position = place;
        }
        next->distance = distance;
        total += distance;
    }
    for (i = 0; i < count; ++i)
        SetTime__9CPathNodeFf(self->nodes[i], self->nodes[i]->distance / total);
    CalculateTimes__9CBasePathFv(self);
}

float ApproximateSplineDistanceToNextNode__9CBasePathCFii(const Path* self, int index, int steps) {
    CPathNode* node = self->nodes[index];
    int nextIndex = 0;
    if (index != self->nodes.size() - 1)
        nextIndex = index + 1;
    CPathNode* next = self->nodes[nextIndex];
    vector3 position = *Position__9CPathNodeCFv(node);
    float distance = 0.0f;
    float step = next->duration / steps;
    float time = node->leaveTime + step;
    for (; steps > 0; --steps) {
        vector3 place;
        if (steps == 1)
            GetPosition__9CPathNodeCFP7vector3(next, &place);
        else
            GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(self, time, &place, 0, 0);
        vector3 delta = place - position;
        distance += x_sqrt__Ff(delta.SquareLength());
        position = place;
        time += step;
    }
    return distance;
}

// Constants of functions that the original linker removed; nothing here reads them.
extern const float lbl_80261098[] = {0.0f, -1.0f, 1e12f, 1.0f, 0.0f};

void NormalizeByDistance__9CBasePathFv(Path* self) {
    int count = self->nodes.size();
    Floats distances;
    resize__Q25x_std32vector_f_Q25x_std12allocator_f__FUif(&distances, count, 0.0f);
    SetTime__9CPathNodeFf(self->nodes[0], 0.0f);
    SetStopTime__9CPathNodeFf(self->nodes[0], 0.0f);
    for (int i = 1; i < count; ++i) {
        SetStopTime__9CPathNodeFf(self->nodes[i], 0.0f);
        distances[i] = ApproximateSplineDistanceToNextNode__9CBasePathCFii(self, i - 1, 512);
    }
    for (int i = 0; i < count; ++i) {
        float distance = distances[i];
        SetTime__9CPathNodeFf(self->nodes[i], distance);
    }
    if (self->type == 2)
        SetTime__9CPathNodeFf(self->nodes[0], ApproximateSplineDistanceToNextNode__9CBasePathCFii(self, count - 1, 512));
    else if (self->type == 3)
        SetTime__9CPathNodeFf(self->nodes[0], ApproximateSplineDistanceToNextNode__9CBasePathCFii(self, 0, 512));
    CalculateTimes__9CBasePathFv(self);
}

void NormalizeBySpeed__9CBasePathFv(Path* self) {
    int count = self->nodes.size();
    Floats distances;
    resize__Q25x_std32vector_f_Q25x_std12allocator_f__FUif(&distances, count, 0.0f);
    SetTime__9CPathNodeFf(self->nodes[0], 0.0f);
    for (int i = 1; i < count; ++i)
        distances[i] = ApproximateSplineDistanceToNextNode__9CBasePathCFii(self, i - 1, 512);
    for (int i = 0; i < count; ++i) {
        float distance = distances[i];
        CPathNode* node = self->nodes[i];
        if (node->duration != 0.0f)
            SetTime__9CPathNodeFf(node, distance / node->duration);
        else
            SetTime__9CPathNodeFf(node, distance);
    }
    if (self->type == 2)
        SetTime__9CPathNodeFf(self->nodes[0], ApproximateSplineDistanceToNextNode__9CBasePathCFii(self, count - 1, 512));
    else if (self->type == 3)
        SetTime__9CPathNodeFf(self->nodes[0], ApproximateSplineDistanceToNextNode__9CBasePathCFii(self, 0, 512));
    CalculateTimes__9CBasePathFv(self);
}

// Constants of functions that the original linker removed; nothing here reads them.
extern const float lbl_802610B4 = 0.0f;

Path* CreateByParsing__5CPathFR15CTextFileParser(Parser* parser) {
    Path* path = _g_Game->CreatePath();
    const char* name = parser->Value();
    path->name = name;
    Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading path named '%s'...\n", path->name.data);
    int depth = parser->Depth();
    parser->Next();
    while (!parser->IsAtEnd() && parser->Depth() >= depth + 1) {
        if (parser->Is("Nodes")) {
            reserve__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FUi(&path->nodes, parser->IntValue());
            parser->Next();
        } else if (parser->Is("Node")) {
            CPathNode* node = CreateByParsing__9CPathNodeFR15CTextFileParser(parser);
            if (node)
                path->AddNode(node);
        } else if (path->ParseProperty(parser)) {
            PropertyFound(parser);
            parser->Next();
        } else {
            parser->Message464("Path property");
            parser->Next();
        }
    }
    CalculateSplineCoefficients__9CBasePathCFv(path);
    CalculateTimes__9CBasePathFv(path);
    if (path->word36 == 1)
        NormalizeBySpeed__9CBasePathFv(path);
    return path;
}

Path* PathWithName__6CPathsCFPCc(const Items<Path*>* self, const char* name) {
    Path* found = 0;
    for (int i = 0; found == 0 && i < self->size(); ++i) {
        Path* path = (*self)[i];
        if (x_stricmp__FPCcT0(path->name.data, name) == 0)
            found = path;
    }
    return found;
}

// The properties of a path.
extern const CProperty MemberProperties__5CPath[] = {
    {"Id", 4, 56, 0},
    {"Period", 13, 24, 0},
    {"UseScale", 8, 28, 0},
    {"UseRotation", 8, 32, 0},
    {"Normalize", 8, 36, 0},
    {"StartAtClosestNode", 8, 60, 0},
    {"InstanceScale", 18, 40, 0},
    {0, 0, 0, 0},
};
// Written here because retail has its strings before the constants of the next functions.
inline int ParsePathProperty(Path* self, Parser* parser) {
    int isUsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__5CPath))
        isUsed = 1;
    else if (parser->Is("Type")) {
        if (parser->ValueIs("Open")) {
            isUsed = 1;
            self->type = 1;
        } else if (parser->ValueIs("Closed")) {
            isUsed = 1;
            self->type = 2;
        } else if (parser->ValueIs("PingPong")) {
            isUsed = 1;
            self->type = 3;
        }
    }
    return isUsed;
}

// Constants of functions that the original linker removed; nothing here reads them.
extern const char lbl_802611EC[] = "More than one path has name: %s";

void fn_80079110(Path* self) {
    self->type = 2;
    self->length = 0.0f;
}

void fn_80079128(Path* self) {
    while (self->nodes.End() > self->nodes.Begin()) {
        delete self->nodes.Back();
        fn_8022FE70(&self->nodes);
    }
}

int GetCount__9CBasePathCFv(int argument0) {
    return reinterpret_cast<Argument0_fn_800791A8*>(argument0)->field8.DoArgument0_fn_800791A8_In80();
}

CPathNode* sym_CBasePath_GetPoint(const Path* self, int index) {
    return self->nodes[index];
}

int GetType__9CBasePathCFv(Argument0_GetType__9CBasePathCFv* argument0) {
    return argument0->field4;
}

int ClosestNodeIndex__9CBasePathCFRC7vector3(const Path* self, const vector3* position) {
    int closest = -1;
    float distance = 0.0f;
    for (int i = 0; i < self->nodes.size(); ++i) {
        vector3 delta = *Position__9CPathNodeCFv(self->nodes[i]) - *position;
        float square = delta.SquareLength();
        if (closest < 0 || square < distance) {
            distance = square;
            closest = i;
        }
    }
    return closest;
}

// Constants of functions that the original linker removed; nothing here reads them.
extern const float lbl_80261214 = 1.0f;

int IsReturning__9CBasePathCFf(const Path* self, float time) {
    int isReturning = 0;
    if (self->type == 3) {
        while (time < 0.0f)
            time += self->length;
        while (time > self->length)
            time -= self->length;
        isReturning = time > self->nodes[self->nodes.size() - 1]->leaveTime;
    }
    return isReturning;
}

Path* __ct__5CPathFv(Path* self) {
    Empty empty;
    fn_8022FE48(&self->nodes, empty);
    fn_80079110(self);
    PathFields* fields = reinterpret_cast<PathFields*>(self);
    fields->table = __vt__5CPath;
    fields->name.data = static_cast<char*>(m_EmptyData__Q25x_std6string);
    fields->id = 0;
    fields->hasScales = 0;
    fields->hasTurns = 0;
    fields->isAbsolute = 0;
    fields->word36 = 0;
    return self;
}

void __dt__5CPathFv(PathFields* self, int flags) {
    self->table = __vt__5CPath;
    self->name.~String();
    fn_80079128(reinterpret_cast<Path*>(self));
    fn_8022F7F0(&self->nodes, 2);
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}

int GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3(const Path* self, float time, vector3* position, quaternion* rotation, vector3* scale) {
    return GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(self, time, position, self->hasTurns ? rotation : 0, self->hasScales ? scale : 0);
}

int ParseProperty__5CPathFR15CTextFileParser(Path* self, Parser* parser) {
    return ParsePathProperty(self, parser);
}

int sym_ct__6CPathsFv(int argument0) {
    Local8___ct__6CPathsFv local8;
    __ct__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FRCQ25x_std18allocator_P5CPath_(argument0, &local8);
    return argument0;
}

void sym_dt__6CPathsFv(Items<Path*>* self, int flags) {
    while (!self->IsEmpty()) {
        delete self->Back();
        pop_back__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__Fv(self);
    }
    __dt__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__Fv(self, 2);
    if (flags & 1)
        operator delete(self);
}

Path* PathWithId__6CPathsCFi(const Items<Path*>* self, int id) {
    Path* found = 0;
    for (int i = 0; found == 0 && i < self->size(); ++i) {
        Path* path = (*self)[i];
        if (path->id == id)
            found = path;
    }
    return found;
}
}
