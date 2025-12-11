#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>
#include <chrono>

extern std::vector<char> sharedData;

char generateRandomChar();
void printResult(const std::string& testName, const long long& timeInMs);
void printHeader(const std::string& title);
void printSeparator();

#endif