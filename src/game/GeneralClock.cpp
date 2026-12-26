// CGeneralClock (0x800B2C2C-0x800B3150): a clock of days, hours, minutes and seconds with its own speed and units.
// INFERRED: the file name, from the class.
// Method names and argument types are from the PS2 release; field names are guesses.

// The constants of this file. The types of those that nothing reads are INFERRED.
extern "C" {
// The last two constants of Font.cpp: they convert whole numbers, and nothing reads them. They are here because the compiler puts them in
// front of others in that file.
extern const double lbl_80266F58 = 4503601774854144.0;
extern const double lbl_80266F60 = 4503601774854144.0;
extern const float lbl_80266F68 = 0.0f;
extern const float lbl_80266F6C = 0.0f;
extern const float lbl_80266F70 = 0.0f;
extern const float lbl_80266F74 = 1.0f;
extern const char lbl_80266F78[] = "";
extern const char lbl_80266F7C[] = "";
extern const char lbl_80266F80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266FAC[] = "OS HALTED in DebugHalt()\n";
}

extern "C" const int& max_i___5x_stdFRCiRCi(const int& a, const int& b);  // the larger one

class CGeneralClock {
public:
    CGeneralClock(int secondsPerMinute, int minutesPerHour, int hoursPerDay, float speed);
    void Set(float seconds, int minutes, int hours, int days);
    void Reset();
    void SetSeconds(float seconds);
    void SetMinutes(int minutes);
    void SetHours(int hours);
    void SetDays(int days);
    int Update(float seconds);
    int AddSeconds(float seconds);
    int AddMinutes(int minutes);
    int AddHours(int hours);
    int AddDays(int days);

private:
    struct CTime {
        float seconds;
        int minutes;
        int hours;
        int days;

        void Set(float newSeconds, int newMinutes, int newHours, int newDays) {
            seconds = newSeconds;
            minutes = newMinutes;
            hours = newHours;
            days = newDays;
        }

        CTime() { Set(0.0f, 0, 0, 0); }
        float Seconds() const { return seconds; }
        int Minutes() const { return minutes; }
        int Hours() const { return hours; }
        int Days() const { return days; }
        void SetSeconds(float value) { seconds = value; }
        void SetMinutes(int value) { minutes = value; }
        void SetHours(int value) { hours = value; }
        void SetDays(int value) { days = value; }
    };

    int hoursPerDay;
    int minutesPerHour;
    int secondsPerMinute;
    float speed;
    CTime time;  // 16
};

// What the Add methods return: the largest unit that changed.
enum { kNothing, kSeconds, kMinutes, kHours, kDays };

int CGeneralClock::AddSeconds(float seconds) {
    int result = kNothing;
    if (seconds > 0.0f) {
        float total = time.Seconds() + seconds;
        int minutes = static_cast<int>(total) / secondsPerMinute;
        result = kSeconds;
        if (minutes > 0) {
            total -= minutes * secondsPerMinute;
            result = AddMinutes(minutes);
        }
        time.SetSeconds(total);
    } else if (seconds < 0.0f) {
        float total = time.Seconds() + seconds;
        result = kSeconds;
        if (total < 0.0f) {
            int whole = max_i___5x_stdFRCiRCi(static_cast<int>(-total), 1);
            int minutes = whole / secondsPerMinute;
            minutes += whole != minutes * secondsPerMinute ? 1 : 0;
            total += minutes * secondsPerMinute;
            if (total < 0.0f) {
                minutes++;
                total += secondsPerMinute;
            }
            result = AddMinutes(-minutes);
        }
        time.SetSeconds(total);
    }
    return result;
}

int CGeneralClock::AddMinutes(int minutes) {
    int result = kNothing;
    if (minutes > 0) {
        int total = time.Minutes() + minutes;
        int hours = total / minutesPerHour;
        result = kMinutes;
        if (hours > 0) {
            total -= hours * minutesPerHour;
            result = AddHours(hours);
        }
        time.SetMinutes(total);
    } else if (minutes < 0) {
        int total = time.Minutes() + minutes;
        result = kMinutes;
        if (total < 0) {
            int hours = (minutesPerHour - total - 1) / minutesPerHour;
            result = AddHours(-hours);
            total += hours * minutesPerHour;
        }
        time.SetMinutes(total);
    }
    return result;
}

int CGeneralClock::AddHours(int hours) {
    int result = kNothing;
    if (hours > 0) {
        int total = time.Hours() + hours;
        int days = total / hoursPerDay;
        result = kHours;
        if (days > 0) {
            total -= days * hoursPerDay;
            result = AddDays(days);
        }
        time.SetHours(total);
    } else if (hours < 0) {
        int total = time.Hours() + hours;
        result = kHours;
        if (total < 0) {
            int days = (hoursPerDay - total - 1) / hoursPerDay;
            result = AddDays(-days);
            total += days * hoursPerDay;
        }
        time.SetHours(total);
    }
    return result;
}

// Constants of functions that the original linker removed; nothing reads them.
extern const float lbl_80266FD8 = 0.0f;

CGeneralClock::CGeneralClock(int secondsPerMinute, int minutesPerHour, int hoursPerDay, float speed) {
    this->secondsPerMinute = secondsPerMinute;
    this->minutesPerHour = minutesPerHour;
    this->hoursPerDay = hoursPerDay;
    this->speed = speed;
    Reset();
}

void CGeneralClock::Set(float seconds, int minutes, int hours, int days) { time.Set(seconds, minutes, hours, days); }

void CGeneralClock::Reset() { time = CTime(); }

void CGeneralClock::SetSeconds(float seconds) {
    time.SetSeconds(0.0f);
    if (seconds > secondsPerMinute)
        AddSeconds(seconds);
    else
        time.SetSeconds(seconds);
}

void CGeneralClock::SetMinutes(int minutes) {
    time.SetMinutes(0);
    if (minutes > minutesPerHour)
        AddMinutes(minutes);
    else
        time.SetMinutes(minutes);
}

void CGeneralClock::SetHours(int hours) {
    time.SetHours(0);
    if (hours > hoursPerDay)
        AddHours(hours);
    else
        time.SetHours(hours);
}

void CGeneralClock::SetDays(int days) { time.SetDays(days); }

int CGeneralClock::Update(float seconds) { return AddSeconds(seconds * speed); }

int CGeneralClock::AddDays(int days) {
    int result = kNothing;
    if (days > 0) {
        result = kDays;
        time.SetDays(time.Days() + days);
    } else if (days < 0) {
        result = kDays;
        time.SetDays(max_i___5x_stdFRCiRCi(time.Days() + days, 0));
    }
    return result;
}

extern const float lbl_80266FF0 = 0.0f;
