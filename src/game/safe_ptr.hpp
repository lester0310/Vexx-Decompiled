#ifndef GAME_SAFE_PTR_HPP
#define GAME_SAFE_PTR_HPP

class CActor;

// The recovered GameCube representation contains three pointer-sized words.
// Recovered operations initialize, link, assign, read, and unlink handles.
// Actor-lifetime invalidation remains unrecovered.
template <class T> class safe_ptr {
public:
    safe_ptr();
    safe_ptr(const safe_ptr &);
    ~safe_ptr();
    operator T *() const;
    safe_ptr &link(T *actor);
    safe_ptr &operator=(const safe_ptr &other);
private:
    safe_ptr *link_0;
    safe_ptr *link_4;
public:
    // Public for files that read it without the library function. A method for that would add a copy of itself to each file that
    // instantiates the whole template.
    T *target_8;
};

#endif
