#ifndef GAME_GENERAL_CLOCK_HPP
#define GAME_GENERAL_CLOCK_HPP
// CGeneralClock: the time of day in a level. Class and method names are from the PS2 build; member names are descriptive.
struct CGeneralClockTime {
    float m_seconds;  // 0
    int m_minutes;    // 4
    int m_hours;      // 8
    int m_days;       // 12
};

class CGeneralClock {
public:
    void AddDays(int days);
    void AddHours(int hours);
    void AddMinutes(int minutes);
    void AddSeconds(float seconds);
    void SetDays(int days);
    void SetHours(int hours);
    void SetMinutes(int minutes);
    void SetSeconds(float seconds);

    int m_hoursPerDay;         // 0
    int m_minutesPerHour;      // 4
    int m_secondsPerMinute;    // 8
    int unknown12;
    CGeneralClockTime m_time;  // 16
};

#endif
