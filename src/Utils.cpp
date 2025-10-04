#include "Utils.h"
#define WIN32_MEAN_AND_LEAN
#include "Windows.h"

void Utils::ShowErrorBox(const std::string& title, const std::string& message)
{
#ifdef _WIN32
#ifdef __MINGW32__
    MessageBox(NULL, message.c_str(), title.c_str(), MB_ICONERROR | MB_OK);
#else
    std::wstring str(message.begin(), message.end());
    std::wstring str1(title.begin(), title.end());
    MessageBox(NULL, str.c_str(), str1.c_str(), MB_ICONERROR | MB_OK);
#endif
#endif
}

void Utils::ShowWarningBox(const std::string& title, const std::string& message)
{
#ifdef _WIN32
#ifdef __MINGW32__
    MessageBox(NULL, message.c_str(), title.c_str(), MB_ICONWARNING | MB_OK);
#else
    std::wstring str(message.begin(), message.end());
    std::wstring str1(title.begin(), title.end());
    MessageBox(NULL, str.c_str(), str1.c_str(), MB_ICONWARNING | MB_OK);
#endif
#endif
}

std::string Utils::ToLower(const std::string& str)
{
    std::string result;
    for (char c : str) result.push_back(tolower(c));
    return result;
}

std::string Utils::ToUpper(const std::string& str)
{
    std::string result;
    for (char c : str) result.push_back(toupper(c));
    return result;
}

float Utils::ParseTime(const std::string& str)
{
    if (str.empty()) return 0;
    if (!StringContainsNumbers(str)) return 0;

    TimeUnit unit = TimeUnit::SECOND;
    int maxIndex = 0;

    if (std::isalnum(str.back()))
    {
        std::string unitStr = "s";
        if (str.length() >= 3)
        {
            maxIndex = str.length() - 2;
            unitStr = "ms";
        }
        else
        {
            maxIndex = str.length() - 1;
            unitStr = str.back();
        }

        unit = StringToTimeUnit(unitStr);
    }

    float baseTime = atof(str.substr(0, maxIndex).c_str());
    float time = 0;

    switch (unit)
    {
    case TimeUnit::MILLISECOND: time = baseTime; break;
    case TimeUnit::SECOND: time = baseTime * 1000; break;
    case TimeUnit::MINUTE: time = baseTime * 60 / 1000; break;
    case TimeUnit::HOUR: time = baseTime * 60 * 60 * 1000; break;
    }

    return time;
}

Operator Utils::ParseOperator(const std::string& str)
{
    if (str.empty()) return Operator::NONE;
    return StringToOperator(std::string() + str.front());
}

bool Utils::StringContainsNumbers(const std::string& str)
{
    for (char c : str) if (isdigit(c)) return true;
    return false;
}

float Utils::ProcessOperator(float baseValue, float value, Operator op)
{
    if (op == Operator::ADD)
    {
        return baseValue + value;
    }
    else if (op == Operator::SUBTRACT)
    {
        return baseValue - value;
    }
    else if (op == Operator::MULTIPLY)
    {
        return baseValue * value;
    }
    else if (op == Operator::DIVIDE)
    {
        return baseValue / value;
    }
 
    return value;
}
