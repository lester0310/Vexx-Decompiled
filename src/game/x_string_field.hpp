#ifndef GAME_X_STRING_FIELD_HPP
#define GAME_X_STRING_FIELD_HPP
// x_std::string for files that only read one, or that need its size as a field of another class.
namespace x_std {
class string {
public:
    unsigned int length() const { return reinterpret_cast<const unsigned int*>(data)[-2]; }
    const char* c_str() const { return data; }

private:
    const char* data;
};
}
#endif
