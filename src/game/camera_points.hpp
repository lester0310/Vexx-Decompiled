#ifndef GAME_CAMERA_POINTS_HPP
#define GAME_CAMERA_POINTS_HPP
// The wanted positions and look-at points of a camera
// Class and function names are from the PS2 build; the virtual functions stand in the order of the method table. INFERRED: the names of the
// fields; a member called unknownN (N is its byte offset) has no evidence for a name yet.
#pragma interface
#include "game/actor.hpp"

// A wanted position or look-at point of the camera
struct CCameraPoint {
    CCameraPoint(vector3 position, float weight, int priority) {
        m_position = position;
        m_weight = weight;
        m_priority = priority;
    }

    vector3 m_position; // 0
    int m_priority;     // 12
    float m_weight;     // 16
    float m_total;      // 20: weight for this update
    char m_name[12];    // 24
};

struct CCameraPoints {
    struct Allocator {
        Allocator() {}
    };
    CCameraPoints() {}
    CCameraPoints(const Allocator& allocator) __asm__("__ct__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FRCQ25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint_");
    ~CCameraPoints();
    void reserve(int size) __asm__("reserve__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FUi");
    void clear() __asm__("clear__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv");
    void push_back(const CCameraPoint& point) __asm__("push_back__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FRCQ214CBlendedCamera19CCameraBlendedPoint");
    int size() const { return m_last - m_first; }
    CCameraPoint& operator[](unsigned int i) { return m_first[i]; }
    const CCameraPoint& operator[](unsigned int i) const { return m_first[i]; }

    Allocator m_allocator;
    CCameraPoint* m_first; // 4
    CCameraPoint* m_last;  // 8
    CCameraPoint* m_end;   // 12
};

#endif
