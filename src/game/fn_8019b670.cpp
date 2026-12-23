// 0x8019B670 (0x74 bytes): destructor. The compiler destroys the vector and calls the base class.
struct Item;

namespace x_std {
template <class T> struct Destroyer {
    void operator()(T& item);
};
template <class T, class Function> Function for_each(T* first, T* last, const Function& function);
template <class T, class Function> inline void destroy(T* first, T* last, const Function& function) {
    for_each(first, last, function);
}
template <class T> class vector_base {
public:
    ~vector_base();
protected:
    int allocator;
    T* first;                               // 4
    T* last;                                // 8
    T* capacity;                            // 12
};
template <class T> class vector : public vector_base<T> {
public:
    ~vector() { destroy(first, last, Destroyer<T>()); }
};
}

class CActor {
    char unknown0[608];
public:
    // 608: table of virtual functions
    virtual ~CActor();
};
class ItemOwner : public CActor {
public:
    virtual void Update();                  // keeps the table of virtual functions in another file
    virtual ~ItemOwner();
private:
    int unknown612[4];
    x_std::vector<Item> items;              // 628
};

ItemOwner::~ItemOwner() {}
