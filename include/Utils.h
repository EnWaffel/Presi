#pragma once

#include "Enums.h"

#include <string>

#define CHECK_MISSING_ATTRIBUTE(node, element, name) if (!node.attribute(name)) { Utils::ShowErrorBox("XML Error", std::string("Missing attribute: ") + name + " (" + element + ")"); return nullptr; }
#define CHECK_MISSING_ATTRIBUTEb(node, element, name) if (!node.attribute(name)) { Utils::ShowErrorBox("XML Error", std::string("Missing attribute: ") + name + " (" + element + ")"); return false; }
#define CHECK_MISSING_ATTRIBUTEoptional(node, element, name) if (!node.attribute(name)) { Utils::ShowErrorBox("XML Error", std::string("Missing attribute: ") + name + " (" + element + ")"); return std::nullopt; }

class Utils
{
public:
    static void ShowErrorBox(const std::string& title, const std::string& message);
    static void ShowWarningBox(const std::string& title, const std::string& message);
    static std::string ToLower(const std::string& str);
    static std::string ToUpper(const std::string& str);
    static float ParseTime(const std::string& str);
    static Operator ParseOperator(const std::string& str);
    static bool StringContainsNumbers(const std::string& str);
    static float ProcessOperator(float baseValue, float value, Operator op);
};