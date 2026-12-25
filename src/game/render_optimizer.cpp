// Render optimizer, 0x800EC8A8 - 0x800EC998.
inline void* operator new(__SIZE_TYPE__, void* place) { return place; }
struct RenderEntry;
struct RenderGrid { char field0[24]; RenderEntry** cells; };
struct RenderGrids { int allocator; RenderGrid** begin; RenderGrid** end; RenderGrid** capacity; RenderGrid* const& at(unsigned i) const { return begin[i]; } };
struct RenderOptimizer { int enabled; RenderGrids* grids; RenderOptimizer() { grids = 0; enabled = 0; } };
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80269BB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269BE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269C00[] = "Filename not saved in release builds.";

void erase__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(RenderEntry**, void*);
void RenderProps__17CSquareRenderGridCFR7CCamera(RenderGrid*, void*);

RenderOptimizer* __ct__16CRenderOptimizerFv(RenderOptimizer* self) {
    return new (self) RenderOptimizer;
}

void RemoveProp__16CRenderOptimizerFR5CPropRPCv(RenderOptimizer* self, void* prop, unsigned* placement) {
    unsigned key = *placement;
    if (key && self->enabled) {
        RenderGrid* grid = self->grids->at((key >> 24) - 1);
        erase__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(grid->cells + (key & 0xffffff), prop);
        *placement = 0;
    }
}

void RenderProps__16CRenderOptimizerCFR7CCamera(RenderOptimizer* self, void* camera) {
    int count = self->grids->end - self->grids->begin;
    for (int i = 0; i < count; ++i) RenderProps__17CSquareRenderGridCFR7CCamera(self->grids->at(i), camera);
}
}
