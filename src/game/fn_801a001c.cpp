// 0x801A001C (0x90 bytes): destructor. The compiler destroys the members and calls the base class.
template <class T> class safe_ptr {
public:
    ~safe_ptr();
private:
    safe_ptr* next;
    safe_ptr* previous;
    T* target;
};
namespace x_std {
class string {
public:
    ~string() {
        if (data != m_EmptyData)
            Delete();
    }
private:
    void Delete();
    char* data;
    static char* m_EmptyData;
};
}

class CActor {
    char unknown0[608];
public:
    // 608: table of virtual functions
    virtual ~CActor();
};
class ArenaBase : public CActor {
    char unknown612[300];
public:
    virtual ~ArenaBase();
};
class Arena : public ArenaBase {
public:
    virtual void Update();                  // keeps the table of virtual functions in another file
    virtual ~Arena();
private:
    x_std::string name;                     // 912
    char unknown916[68];
    safe_ptr<CActor> actors[4];             // 984
};

Arena::~Arena() {}
