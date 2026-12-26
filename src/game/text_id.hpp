#ifndef GAME_TEXT_ID_HPP
#define GAME_TEXT_ID_HPP
// CTextId: the number of a text, the group in the high half and the place in the group in the low half. Class and function names are from the PS2
// build. Member names are descriptive.
class CTextFileParser;
namespace x_std {
class string;
}

class CTextId {
public:
    CTextId();
    void SetTextId(unsigned int id);
    void SetGroupId(short id);
    void SetNumber(unsigned short number);
    int ParseProperty(CTextFileParser& parser, const char* fileProperty, const char* textProperty);

    static void TranslateEscapeSequences(x_std::string& text);

    short Group() const { return m_group; }
    unsigned short Number() const { return m_number; }

    unsigned int m_id;        // 0: 0 for none
    short m_group;            // 4
    unsigned short m_number;  // 6: the first one; 0 for 1
};
#endif
