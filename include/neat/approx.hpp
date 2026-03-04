/**
 @file      neat/approx.hpp
 @author    Pim Pieters
 @brief     Approximating comparision between strings and numeric values.
 @copyright See bottom of file

 IMPORTANT: Add the following line to one C++ source file before the include to create the implementation:
    #define NEAT_APPROX_IMPLEMENTATION

  e.g.:
    // source.cpp
    ...
    ...
    #define NEAT_APPROX_IMPLEMENTATION
    #include <neat/approx.hpp

 This library includes several functions to perform approximating comparisons, made public through the `approx`
 function, in order to provide an easy and clean way to compare results. Two types of comparisons are added,
 namely numeric comparison and string comparison. An example use case would be:

   `1.0 / 2.0 == approx(0.5)`

 For numeric comparison, two valid arithmetic types are compared with an epsilon value. In this case, two numbers
 are deemed equal if their absolute difference is less than the provided epsilon value. By default, this epsilon
 value is 1e-8. Internally, all the numbers are converted to doubles, and thus inaccurate results may be obtained
 for large values. Because everything gets converted to doubles, mixing numeric types is possible, for example:

    `1 == approx(1.0f)`

 An epsilon value can be passed as argument, for more user control.

    `0.500001 == approx(0.5, 1e-4)`
    `0.500001 != approx(0.5, 1e-8)`

 For string comparison, two strings are deemed equal if their relative Levenshtein distance is small enough. More
 specifically, two strings a and b are equal if the following conditions holds true:

    `levenshtein(a, b) / (a.length + b.length) < epsilon`

 String comparison can be done with case sensitivity enabled or disabled, and a custom epsilon threshold can be set.

    `"I LOVE DOGS" != approx("i love dogs", true)`
    `"I LOVE DOGS" == approx("i love dogs", false)`

    `"i love dogs" != approx("i love cats", false, 0.05)`
    `"i love dogs" == approx("i love cats", false, 0.20)`


 Only equality comparison is supported. By C++'s default behavior, this also means that the inequality operator is
 supported.
 */

#ifndef NEAT_APPROX_HPP_
#define NEAT_APPROX_HPP_

#include <string>
#include <type_traits>

namespace neat::approx {

// Helper class to perform approximate numeric comparisons
struct approx_number {
    double value;
    double epsilon;
};

// Helper class to perform approximate string comparisons
struct approx_string {
    std::string value;
    double      epsilon;
    bool        case_sensitive;
};

/**
 * @brief Create an approximation of a number. Internally, this number will be cast to a double.
 *
 * @param value The value to be approximated.
 * @param epsilon The epsilon value to be used for comparison. Defaults to 1e-8.
 * @return approx_number An object containing the approximated number, which can be used for equality comparison.
 */
template <typename T, typename std::enable_if<std::is_arithmetic<T>::value>::type* = nullptr>
approx_number approx(T value, double epsilon = 1e-8);

/**
 * @brief Create an approximation a string.
 *
 * @param value The string to be used for comparision.
 * @param case_sensitive Whether the string should be compared case-sensitively. Defaults to true.
 * @param epsilon The epsilon value used for the comparison. Defaults to 0.05.
 * @return approx_string An object containing the approximated string, which can be used for equality comparison.
 */
inline approx_string approx(const char* value, bool case_sensitive = true, double epsilon = 0.05);

/**
 * @brief Create an approximation a string.
 *
 * @param value The string to be used for comparision.
 * @param case_sensitive Whether the string should be compared case-sensitively. Defaults to true.
 * @param epsilon The epsilon value used for the comparison. Defaults to 0.05.
 * @return approx_string An object containing the approximated string, which can be used for equality comparison.
 */
inline approx_string approx(const std::string& value, bool case_sensitive = true, double epsilon = 0.5);

template <typename T, typename std::enable_if<std::is_arithmetic<T>::value>::type* = nullptr>
bool operator==(T value, const approx_number& approx);

template <typename T, typename std::enable_if<std::is_arithmetic<T>::value>::type* = nullptr>
bool operator==(const approx_number& approx, T value);

inline bool operator==(const approx_string& approx, const char* value);
inline bool operator==(const approx_string& approx, const std::string& value);
inline bool operator==(const char* value, const approx_string& approx);
inline bool operator==(const std::string& value, const approx_string& approx);

/**
 * @brief Calculate the Levenshtein distance between two strings.
 *
 * @param a The first string to be compared.
 * @param b The second string to be compared.
 * @param case_sensitive Whether or not letters should be compared case-sensitively.
 * @return size_t The total Levenshtein distance between two strings.
 */
inline size_t levenshtein(const std::string& a, const std::string& b, bool case_sensitive);

}  // namespace neat::approx

#pragma region template implementations

template <typename T, typename std::enable_if<std::is_arithmetic<T>::value>::type*>
bool neat::approx::operator==(T value, const neat::approx::approx_number& approx) {
    return std::abs(static_cast<double>(value) - approx.value) <= std::abs(approx.epsilon);
}

template <typename T, typename std::enable_if<std::is_arithmetic<T>::value>::type*>
bool neat::approx::operator==(const neat::approx::approx_number& approx, T value) {
    return operator==(value, approx);
}

#pragma endregion template implementations

#pragma region implementations

#ifdef NEAT_APPROX_IMPLEMENTATION

template <typename T, typename std::enable_if<std::is_arithmetic<T>::value>::type*>
neat::approx::approx_number neat::approx::approx(T value, double epsilon) {
    approx_number approx;
    approx.value   = static_cast<double>(value);
    approx.epsilon = epsilon;
    return approx;
}

inline neat::approx::approx_string neat::approx::approx(const char* value, bool case_sensitive, double epsilon) {
    approx_string approx;
    approx.value          = std::string(value);
    approx.case_sensitive = case_sensitive;
    approx.epsilon        = epsilon;
    return approx;
}

inline neat::approx::approx_string neat::approx::approx(const std::string& value, bool case_sensitive, double epsilon) {
    approx_string approx;
    approx.value          = std::string(value);
    approx.case_sensitive = case_sensitive;
    approx.epsilon        = epsilon;
    return approx;
}

inline size_t neat::approx::levenshtein(const std::string& a, const std::string& b, bool case_sensitive) {
    // Shouldn't be an issue as long as the strings aren't very long, which is not the use case for this library.
    size_t distances[a.size() + 1][b.size() + 1];

    for (size_t ia = 0; ia < a.size(); ia++)
        distances[ia][0] = ia;
    for (size_t ib = 0; ib < b.size(); ib++)
        distances[0][ib] = ib;

    for (size_t ia = 1; ia <= a.size(); ia++) {
        for (size_t ib = 1; ib <= b.size(); ib++) {
            char   ca        = a[ia - 1];
            char   cb        = b[ib - 1];
            bool   equal     = case_sensitive ? (ca == cb) : (std::tolower(ca) == std::tolower(cb));
            size_t subs_cost = equal ? 0 : 1;

            size_t deletion     = distances[ia - 1][ib] + 1;
            size_t insertion    = distances[ia][ib - 1] + 1;
            size_t substitution = distances[ia - 1][ib - 1] + subs_cost;
            distances[ia][ib]   = std::min(std::min(deletion, insertion), substitution);
        }
    }

    return distances[a.size()][b.size()];
}

inline bool neat::approx::operator==(const neat::approx::approx_string& approx, const char* value) {
    // Conversion isn't optimal, and could be improved
    return neat::approx::operator==(approx, std::string(value));
}

inline bool neat::approx::operator==(const neat::approx::approx_string& approx, const std::string& value) {
    // The distance ratio between two strings is calculated as
    // (1 - levenshtein(a,b)) / (a.length + b.length)
    size_t distance     = neat::approx::levenshtein(approx.value, value, approx.case_sensitive);
    size_t total_length = approx.value.size() + value.size();
    double ratio        = static_cast<double>(distance) / (static_cast<double>(total_length));
    return ratio <= approx.epsilon;
}

inline bool neat::approx::operator==(const char* value, const neat::approx::approx_string& approx) {
    return neat::approx::operator==(approx, value);
}

inline bool neat::approx::operator==(const std::string& value, const neat::approx::approx_string& approx) {
    return neat::approx::operator==(approx, value);
}

#endif  // NEAT_APPROX_IMPLEMENTATION

#pragma endregion implementations

#endif  // NEAT_APPROX_HPP_

/**

MIT License

Copyright (c) 2026 Pim Pieters

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/