#ifndef GAME_HISTORY_ITEM_HPP
#define GAME_HISTORY_ITEM_HPP
// CHistoryItem: a value that the saved game keeps. Class and function names are from the PS2 build. Member names are descriptive.
class CTextFileParser;

class CHistoryItem {
public:
    CHistoryItem();
    int ParseProperty(CTextFileParser& parser, const char* fileProperty, const char* itemProperty);
    void SetHistoryItem(unsigned int id);

    unsigned int m_id;      // 0: the history in the high half, the item in the low half
    short m_history;        // 4
    unsigned short m_item;  // 6
};
#endif
