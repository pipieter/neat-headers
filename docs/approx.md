# Neat approx

Library to perform approximating equality comparison. Two comparisons are supported, namely numeric comparison and string comparison.

## Numeric comparison

Compares if two numbers are roughly equal. Two numbers are deemed equal if their absolute difference is less than a provided epsilon value, which defaults to 1e-8. Internally, the two numbers are cast to doubles to perform the comparison.

```C++
using neat::approx::approx;

// On most systems, this first comparison fails due to floating point errors
assert(0.3 != 0.1 + 0.2);
assert(0.3 == approx(0.1 + 0.2));

assert(0.500001 == approx(0.5, 1e-4));
assert(0.500001 != approx(0.5, 1e-8));
```

## String comparison

Compares if two strings are roughly equal. Two strings are equal if their relative Levenshtein distance is less than a provided epsilon value, which defaults to 0.05. Case-sensitive comparison can be enabled or disabled, and is enabled by default.

```C++
using neat::approx::approx;

assert("I LOVE DOGS" != approx("i love dogs"));
assert("I LOVE DOGS" == approx("i love dogs", false));

assert("i love dogs" != approx("i love cats", false, 0.05));
assert("i love dogs" == approx("i love cats", false, 0.20));
```
