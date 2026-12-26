#ifndef GAME_LANGUAGES_HPP
#define GAME_LANGUAGES_HPP

// The languages of the game. Class, method and type names are from the PS2 build; member names and enumerators are ours, from the texts.
class Languages {
public:
    enum LanguageType { kNone, kAmerican, kBritish, kFrench, kGerman, kJapanese, kSpanish, kItalian };

    struct CInfo {
        int m_type;                // 0: LanguageType
        const char* m_name;        // 4
        const char* m_folderName;  // 8: 0 without a language
    };
    static const CInfo* Info(LanguageType type);
};

#endif
