# Complete C Strings Guide – From Fundamentals to DSA Problems

## Learning Roadmap

This guide covers C strings from the basics to commonly used DSA patterns and interview-style problems.

1. What strings are and how C stores them
2. Declaration, initialization, and memory representation
3. Taking string input and displaying output
4. Traversing strings using loops
5. Standard string-library functions
6. Character functions from `ctype.h`
7. `sizeof()` versus `strlen()`
8. Passing strings to functions
9. Important DSA patterns for strings
10. Practical string problems with complete C solutions
11. Additional interview practice problems
12. Common mistakes
13. Mini project: Student Name Analyzer

---

# Part 1 – Understanding Strings

## 1. Why Do We Need Strings?

Applications frequently need to store information such as:

- Student names
- Email addresses
- Passwords
- Product names
- Messages
- Usernames

A single character can be stored using a `char` variable:

```c
char ch = 'A';
```

To store an entire name, use a character array:

```c
char name[] = "Pranav";
```

A **string in C is a sequence of characters stored in a character array and terminated by a null character (`'\0'`)**.

## 2. How Does C Store a String?

Consider:

```c
char name[] = "HELLO";
```

C stores the characters in consecutive array positions, followed by a null character:

| Index | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Value | `H` | `E` | `L` | `L` | `O` | `\0` |

The string has five visible characters, but the array requires six positions because the final position stores `\0`.

Equivalent character-by-character initialization:

```c
char name[] = {'H', 'E', 'L', 'L', 'O', '\0'};
```

The null character tells C where the string ends.

### Null Character vs Character `'0'`

| Value | Meaning |
|---|---|
| `'0'` | The visible digit zero |
| `'\0'` | The null character; marks the end of a string |
| `0` | Integer zero |

The null character is not the same as the visible digit `'0'`.

## 3. Character vs String

```c
char ch = 'A';
char str[] = "A";
```

| Expression | Meaning |
|---|---|
| `'A'` | A single character constant |
| `"A"` | A string containing `A` followed by `\0` |
| `sizeof(ch)` | Usually 1 byte |
| `sizeof(str)` | 2 bytes |

Remember:

- Single quotes represent a character constant.
- Double quotes represent a string literal.

---

# Part 2 – Declaring and Initializing Strings

There are several ways to declare and initialize strings in C.

## Method 1: Declare and Initialize

```c
char name[] = "Pranav";
```

The compiler determines the required array size, including the null terminator.

## Method 2: Specify the Array Size

```c
char name[20] = "Pranav";
```

The array has room for 20 characters, including the null terminator.

## Method 3: Initialize Character by Character

```c
char name[] = {'P', 'r', 'a', 'n', 'a', 'v', '\0'};
```

## Method 4: Assign Characters After Declaration

```c
char name[20];

name[0] = 'H';
name[1] = 'i';
name[2] = '\0';
```

The null character must be added to mark the end of the string.

## 4. Why Can't We Assign a String to an Array After Declaration?

This is valid:

```c
char name[20] = "Pranav";
```

This is not valid:

```c
char name[20];

name = "Pranav";  // Invalid: arrays cannot be assigned this way
```

Use `strcpy()` to copy a string into an existing character array:

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char name[20];

    strcpy(name, "Pranav");

    printf("%s", name);

    return 0;
}
```

The destination array must have enough space for the copied characters and the null terminator.

## 5. Character Array vs Character Pointer

Consider:

```c
char name1[] = "Hello";
char *name2 = "Hello";
```

- `name1` is a modifiable character array.
- `name2` points to a string literal, which must not be modified.

```c
name1[0] = 'Y';  // Valid

name2[0] = 'Y';  // Undefined behavior
```

Use a character array when the string needs to be modified:

```c
char name[] = "Hello";
```

Use a pointer to `const char` when referring to a string literal that should not be modified:

```c
const char *message = "Welcome";
```

---

# Part 3 – Taking Input and Displaying Strings

## 6. Taking Input Using `scanf()`

```c
#include <stdio.h>

int main()
{
    char name[20];

    printf("Enter your name: ");
    scanf("%19s", name);

    printf("Hello, %s", name);

    return 0;
}
```

Example input:

```text
Pranav
```

Output:

```text
Hello, Pranav
```

However, `%s` stops reading when it encounters whitespace.

For example, if the input is:

```text
Pranav Sharma
```

Only `Pranav` is stored by this `scanf()` call.

The format specifier `%19s` limits the input to 19 characters, leaving one position for the null terminator in the 20-character array. Always choose the field width based on the destination array's capacity.

## 7. Taking a Full Line Using `fgets()`

`fgets()` can read spaces and is generally a better choice when a full line is required.

```c
#include <stdio.h>

int main()
{
    char name[50];

    printf("Enter your full name: ");
    fgets(name, sizeof(name), stdin);

    printf("Hello, %s", name);

    return 0;
}
```

Example input:

```text
Pranav Sharma
```

Output:

```text
Hello, Pranav Sharma
```

### Removing the Newline Stored by `fgets()`

When there is enough space, `fgets()` stores the newline character (`\n`) as part of the input.

For example, the stored characters may look like this:

```text
P r a n a v \n \0
```

Use `strcspn()` to replace the newline with the null character:

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char name[50];

    printf("Enter your full name: ");
    fgets(name, sizeof(name), stdin);

    name[strcspn(name, "\n")] = '\0';

    printf("Hello, %s", name);

    return 0;
}
```

### `scanf()` vs `fgets()`

| Feature | `scanf("%s", ...)` | `fgets()` |
|---|---|---|
| Reads one word | Yes | Yes |
| Reads spaces | No | Yes |
| Reads a full line | No | Yes |
| Supports a size limit | Yes, with a field width | Yes, using the buffer size |
| Stores the newline | No | Usually, if it fits |

**Do not use `gets()`.** It does not limit how much input is stored and can cause buffer overflows. It was removed from the C standard in C11.

---

# Part 4 – Traversing a String

Strings can be traversed in a way similar to arrays.

Consider:

```c
char name[] = "Pranav";
```

Individual characters can be accessed using indexes:

```c
printf("%c", name[0]);  // P
printf("%c", name[1]);  // r
printf("%c", name[2]);  // a
```

## 8. Traversing Using a `for` Loop

```c
#include <stdio.h>

int main()
{
    char name[] = "Pranav";

    for (int i = 0; name[i] != '\0'; i++)
    {
        printf("%c\n", name[i]);
    }

    return 0;
}
```

Output:

```text
P
r
a
n
a
v
```

The condition:

```c
name[i] != '\0'
```

means that the loop continues until it reaches the null character.

## 9. Finding String Length Manually

```c
#include <stdio.h>

int main()
{
    char str[] = "Hello";

    int count = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        count++;
    }

    printf("Length = %d", count);

    return 0;
}
```

Output:

```text
Length = 5
```

The null character is not included in the string length.

---

# Part 5 – Standard String Library Functions

C provides predefined functions for working with strings. Most commonly used string functions are declared in:

```c
#include <string.h>
```

## 10. `strlen()` – Find String Length

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char str[] = "Programming";

    size_t length = strlen(str);

    printf("Length = %zu", length);

    return 0;
}
```

Output:

```text
Length = 11
```

`strlen()` counts characters until `\0`. It does not count the null terminator.

## 11. `strcpy()` – Copy One String into Another

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char source[] = "Hello";
    char destination[20];

    strcpy(destination, source);

    printf("%s", destination);

    return 0;
}
```

Output:

```text
Hello
```

Syntax:

```c
strcpy(destination, source);
```

It copies the source string, including its terminating null character. The destination must have enough capacity.

## 12. `strcat()` – Join Two Strings

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char first[50] = "Hello ";
    char second[] = "World";

    strcat(first, second);

    printf("%s", first);

    return 0;
}
```

Output:

```text
Hello World
```

`strcat()` appends the source string to the end of the destination string. The destination must have enough remaining capacity for the appended characters and the null terminator.

## 13. `strcmp()` – Compare Two Strings

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char str1[] = "Apple";
    char str2[] = "Apple";

    int result = strcmp(str1, str2);

    if (result == 0)
    {
        printf("Strings are equal");
    }
    else
    {
        printf("Strings are not equal");
    }

    return 0;
}
```

Output:

```text
Strings are equal
```

### What Does `strcmp()` Return?

| Result | Meaning |
|---|---|
| `0` | Strings are equal |
| Negative value | The first string comes before the second in comparison order |
| Positive value | The first string comes after the second in comparison order |

Do not assume that `strcmp()` always returns exactly `-1`, `0`, or `1`.

### Comparing `==` and `strcmp()`

This is not the correct way to compare the contents of two character arrays:

```c
if (str1 == str2)
{
    // Not a string-content comparison
}
```

Use:

```c
if (strcmp(str1, str2) == 0)
{
    printf("Strings are equal");
}
```

## 14. `strchr()` – Find a Character

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char str[] = "programming";

    char *result = strchr(str, 'g');

    if (result != NULL)
    {
        printf("Character found: %s", result);
    }
    else
    {
        printf("Character not found");
    }

    return 0;
}
```

Output:

```text
gramming
```

`strchr()` returns a pointer to the first occurrence of the specified character. Printing that pointer with `%s` displays the string beginning at the matched character.

## 15. `strstr()` – Find a Substring

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char str[] = "I love programming";

    char *result = strstr(str, "program");

    if (result != NULL)
    {
        printf("Substring found: %s", result);
    }
    else
    {
        printf("Substring not found");
    }

    return 0;
}
```

Output:

```text
programming
```

`strstr()` returns a pointer to the first occurrence of the substring, or `NULL` if it is not found.

## 16. `strncpy()` – Copy with a Maximum Character Count

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char source[] = "Programming";
    char destination[20];

    strncpy(destination, source, 5);
    destination[5] = '\0';

    printf("%s", destination);

    return 0;
}
```

Output:

```text
Progr
```

`strncpy()` does not guarantee null termination when the source length is at least the specified limit. The example explicitly adds `\0`.

## 17. `strncat()` and `strncmp()`

These functions limit the number of characters appended or compared.

```c
strncat(destination, source, 3);
```

Appends at most three characters from `source` to `destination`.

```c
strncmp(str1, str2, 3);
```

Compares at most the first three characters of the strings.

The destination of `strncat()` still needs enough space for the existing string, the appended characters, and the null terminator.

## String Function Quick Reference

| Function | Purpose |
|---|---|
| `strlen()` | Find string length |
| `strcpy()` | Copy a string |
| `strncpy()` | Copy up to a specified count |
| `strcat()` | Join strings |
| `strncat()` | Append up to a specified count |
| `strcmp()` | Compare strings |
| `strncmp()` | Compare up to a specified count |
| `strchr()` | Find a character |
| `strrchr()` | Find the last occurrence of a character |
| `strstr()` | Find a substring |
| `strtok()` | Split a string using delimiters |

`strtok()` modifies the original string by replacing delimiter positions with null characters. It is useful for splitting text into tokens.

---

# Part 6 – Character Functions from `ctype.h`

Another useful standard header is:

```c
#include <ctype.h>
```

It provides functions for classifying and converting individual characters.

| Function | Purpose |
|---|---|
| `toupper(ch)` | Convert a character to uppercase |
| `tolower(ch)` | Convert a character to lowercase |
| `isalpha(ch)` | Check whether a character is alphabetic |
| `isdigit(ch)` | Check whether a character is a digit |
| `isalnum(ch)` | Check whether a character is an alphabetic character or digit |
| `isspace(ch)` | Check whether a character is whitespace |
| `islower(ch)` | Check whether a character is lowercase |
| `isupper(ch)` | Check whether a character is uppercase |
| `ispunct(ch)` | Check whether a character is punctuation |

Example:

```c
#include <stdio.h>
#include <ctype.h>

int main()
{
    char ch = 'a';

    printf("Uppercase: %c\n", toupper((unsigned char)ch));

    char ch2 = '7';

    if (isdigit((unsigned char)ch2))
    {
        printf("It is a digit");
    }

    return 0;
}
```

Output:

```text
Uppercase: A
It is a digit
```

When passing a possibly signed `char` to a function from `ctype.h`, cast it to `unsigned char` first. This prevents undefined behavior for negative character values.

---

# Part 7 – Understanding `sizeof()` vs `strlen()`

This is a common C interview question.

```c
#include <stdio.h>
#include <string.h>

int main()
{
    char name[] = "Hello";

    printf("sizeof = %zu\n", sizeof(name));
    printf("strlen = %zu\n", strlen(name));

    return 0;
}
```

Output:

```text
sizeof = 6
strlen = 5
```

Why?

- `sizeof(name)` gives the total number of bytes occupied by the array.
- `strlen(name)` gives the number of characters before the null terminator.

The array contains six elements: `H`, `e`, `l`, `l`, `o`, and `\0`.

## `sizeof()` with an Array and a Pointer

```c
#include <stdio.h>

int main()
{
    char name[] = "Hello";
    char *ptr = name;

    printf("Array size = %zu\n", sizeof(name));
    printf("Pointer size = %zu\n", sizeof(ptr));

    return 0;
}
```

`sizeof(name)` gives the size of the array. `sizeof(ptr)` gives the size of the pointer, which depends on the system and architecture.

---

# Part 8 – Passing Strings to Functions

Strings can be passed to functions in a way similar to arrays.

## Example 1: Print a String

```c
#include <stdio.h>

void printString(const char str[])
{
    printf("%s", str);
}

int main()
{
    char name[] = "Pranav";

    printString(name);

    return 0;
}
```

The `const` qualifier indicates that `printString()` does not modify the string.

## Example 2: Find Length Using a Function

```c
#include <stdio.h>

int findLength(const char str[])
{
    int count = 0;

    while (str[count] != '\0')
    {
        count++;
    }

    return count;
}

int main()
{
    char str[] = "Programming";

    printf("Length = %d", findLength(str));

    return 0;
}
```

## Example 3: Modify a String Through a Function

```c
#include <stdio.h>

void convertToUpper(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            str[i] = str[i] - 32;
        }
    }
}

int main()
{
    char name[] = "pranav";

    convertToUpper(name);

    printf("%s", name);

    return 0;
}
```

Output:

```text
PRANAV
```

This example uses ASCII character values. For general character conversion, prefer `toupper()` with an `unsigned char` cast.

When a character array is passed to a function, the function can modify the original array elements. Those changes are visible to the caller.

A function does not automatically know the capacity of the original array. Pass the capacity separately whenever a function writes into a character buffer.

---

# Part 9 – Important DSA Patterns for Strings

Understanding these patterns makes it easier to solve many string problems.

## Pattern 1: Traversal

Move from the first character to the null terminator.

```c
for (int i = 0; str[i] != '\0'; i++)
{
    // Process str[i]
}
```

## Pattern 2: Two Pointers

Use one pointer at the beginning and another at the end.

```c
int left = 0;
int right = strlen(str) - 1;

while (left < right)
{
    // Compare or swap characters

    left++;
    right--;
}
```

This pattern is useful for reversing strings and checking palindromes.

## Pattern 3: Frequency Counting

Maintain a count of how often each byte value occurs.

```c
int freq[256] = {0};

for (int i = 0; str[i] != '\0'; i++)
{
    unsigned char ch = (unsigned char)str[i];
    freq[ch]++;
}
```

This fixed-size frequency array is suitable for ordinary byte-oriented or ASCII problems. It is not a complete solution for counting Unicode characters in UTF-8 text.

## Pattern 4: Read and Write Pointers

Read every character, but write only the characters that should remain.

```c
int read = 0;
int write = 0;
```

This pattern is useful for removing spaces, removing duplicate characters, and filtering characters.

## Pattern 5: Character Normalization

Convert letters to a consistent case before comparing them.

```c
char ch = (char)tolower((unsigned char)str[i]);
```

This is useful for case-insensitive comparisons.

---

# Part 10 – Practical String Problems with Solutions

The following problems move from basic traversal to common interview patterns.

## Problem 1: Find the Length of a String Without `strlen()`

**Problem:** Given a string, find its length without using the library function.

Input:

```text
Programming
```

Output:

```text
11
```

### Solution

```c
#include <stdio.h>

int findLength(char str[])
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        count++;
    }

    return count;
}

int main()
{
    char str[] = "Programming";

    printf("Length = %d", findLength(str));

    return 0;
}
```

**Logic:** Increment the count until `\0` is found.

- Time complexity: O(n)
- Auxiliary space complexity: O(1)

## Problem 2: Count Vowels and Consonants

**Problem:** Count the number of vowels and consonants in a string.

Input:

```text
programming
```

Output:

```text
Vowels = 3
Consonants = 8
```

### Solution

```c
#include <stdio.h>
#include <ctype.h>

int main()
{
    char str[] = "programming";

    int vowels = 0;
    int consonants = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        char ch = (char)tolower((unsigned char)str[i]);

        if (ch >= 'a' && ch <= 'z')
        {
            if (ch == 'a' || ch == 'e' || ch == 'i' ||
                ch == 'o' || ch == 'u')
            {
                vowels++;
            }
            else
            {
                consonants++;
            }
        }
    }

    printf("Vowels = %d\n", vowels);
    printf("Consonants = %d\n", consonants);

    return 0;
}
```

**Logic:** First check whether a character is an alphabetic character. Then check whether it is a vowel or consonant. Spaces, digits, and punctuation are ignored.

- Time complexity: O(n)
- Auxiliary space complexity: O(1)

## Problem 3: Reverse a String

**Problem:** Reverse a string without using a predefined reverse function.

Input:

```text
hello
```

Output:

```text
olleh
```

### Solution – Two Pointers

```c
#include <stdio.h>
#include <string.h>

void reverseString(char str[])
{
    int left = 0;
    int right = (int)strlen(str) - 1;

    while (left < right)
    {
        char temp = str[left];

        str[left] = str[right];
        str[right] = temp;

        left++;
        right--;
    }
}

int main()
{
    char str[] = "hello";

    reverseString(str);

    printf("%s", str);

    return 0;
}
```

### Dry Run

Starting string:

```text
hello
```

| Left character | Right character | Operation |
|---|---|---|
| `h` | `o` | Swap |
| `e` | `l` | Swap |
| `l` | `l` | Stop |

Final string:

```text
olleh
```

**Logic:** Start at both ends and swap characters until the pointers meet.

- Time complexity: O(n)
- Auxiliary space complexity: O(1)

## Problem 4: Check Whether a String Is a Palindrome

A palindrome reads the same forward and backward.

Examples:

```text
madam
level
racecar
```

A non-palindrome example:

```text
hello
```

### Solution

```c
#include <stdio.h>
#include <string.h>

int isPalindrome(char str[])
{
    int left = 0;
    int right = (int)strlen(str) - 1;

    while (left < right)
    {
        if (str[left] != str[right])
        {
            return 0;
        }

        left++;
        right--;
    }

    return 1;
}

int main()
{
    char str[] = "madam";

    if (isPalindrome(str))
    {
        printf("Palindrome");
    }
    else
    {
        printf("Not a palindrome");
    }

    return 0;
}
```

This version is case-sensitive and considers spaces and punctuation. A useful extension is to make `Madam` or `A man, a plan, a canal: Panama` count as palindromes by normalizing characters and skipping non-alphanumeric characters.

- Time complexity: O(n)
- Auxiliary space complexity: O(1)

## Problem 5: Count the Frequency of Each Character

**Problem:** Count how many times each character appears.

Input:

```text
banana
```

Output:

```text
b = 1
a = 3
n = 2
```

### Solution

```c
#include <stdio.h>

int main()
{
    char str[] = "banana";

    int freq[256] = {0};

    for (int i = 0; str[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)str[i];
        freq[ch]++;
    }

    for (int i = 0; i < 256; i++)
    {
        if (freq[i] > 0)
        {
            printf("%c = %d\n", i, freq[i]);
        }
    }

    return 0;
}
```

### Understanding the Logic

The frequency array has 256 positions. Each position represents a possible byte value. Whenever a character appears, the corresponding frequency is increased.

| Character | Frequency |
|---|---:|
| `b` | 1 |
| `a` | 3 |
| `n` | 2 |

This implementation counts bytes and is suitable for ordinary ASCII input. UTF-8 characters may occupy multiple bytes, so Unicode-aware text processing requires a different approach.

- Time complexity: O(n + 256), effectively O(n) for this fixed-size table
- Auxiliary space complexity: O(256), effectively O(1)

## Problem 6: Remove Spaces from a String

**Problem:** Remove all whitespace characters from a string.

Input:

```text
I love programming
```

Output:

```text
Iloveprogramming
```

### Solution

```c
#include <stdio.h>
#include <ctype.h>

void removeSpaces(char str[])
{
    int read = 0;
    int write = 0;

    while (str[read] != '\0')
    {
        if (!isspace((unsigned char)str[read]))
        {
            str[write] = str[read];
            write++;
        }

        read++;
    }

    str[write] = '\0';
}

int main()
{
    char str[] = "I love programming";

    removeSpaces(str);

    printf("%s", str);

    return 0;
}
```

### Understanding the Two Variables

- `read` checks every character.
- `write` stores only the characters that should remain.

When a whitespace character is found, it is skipped.

This is the **read/write pointer technique**, which is also used in array problems such as removing duplicates and moving zeros.

- Time complexity: O(n)
- Auxiliary space complexity: O(1)

## Problem 7: Remove Duplicate Characters

**Problem:** Keep only the first occurrence of each character.

Input:

```text
programming
```

Output:

```text
progamin
```

### Solution

```c
#include <stdio.h>

void removeDuplicates(char str[])
{
    int seen[256] = {0};

    int read = 0;
    int write = 0;

    while (str[read] != '\0')
    {
        unsigned char ch = (unsigned char)str[read];

        if (seen[ch] == 0)
        {
            str[write] = str[read];
            write++;
            seen[ch] = 1;
        }

        read++;
    }

    str[write] = '\0';
}

int main()
{
    char str[] = "programming";

    removeDuplicates(str);

    printf("%s", str);

    return 0;
}
```

### Why Does This Work?

As the string is read, each encountered character is marked as seen. When a repeated character is found, it is skipped.

The `write` pointer keeps the retained characters together at the beginning of the same array.

- Time complexity: O(n + 256), effectively O(n)
- Auxiliary space complexity: O(256), effectively O(1)

## Problem 8: Check Whether Two Strings Are Anagrams

Two strings are anagrams if they contain exactly the same characters with the same frequencies, regardless of their order.

Example:

```text
listen
silent
```

Output:

```text
Anagram
```

A non-anagram example:

```text
hello
world
```

Output:

```text
Not anagram
```

### Solution

```c
#include <stdio.h>
#include <string.h>

int areAnagrams(char str1[], char str2[])
{
    if (strlen(str1) != strlen(str2))
    {
        return 0;
    }

    int freq[256] = {0};

    for (int i = 0; str1[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)str1[i];
        freq[ch]++;
    }

    for (int i = 0; str2[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)str2[i];
        freq[ch]--;
    }

    for (int i = 0; i < 256; i++)
    {
        if (freq[i] != 0)
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    char str1[] = "listen";
    char str2[] = "silent";

    if (areAnagrams(str1, str2))
    {
        printf("Anagram");
    }
    else
    {
        printf("Not anagram");
    }

    return 0;
}
```

### Understanding the Frequency Logic

For `listen`, character frequencies are increased. For `silent`, the same frequencies are decreased.

If every frequency becomes zero, both strings contain exactly the same characters.

This version is case-sensitive and counts spaces and punctuation. Therefore, `Listen` and `Silent` are not considered anagrams by this exact implementation. A useful extension is to ignore case and whitespace.

- Time complexity: O(n + 256), effectively O(n)
- Auxiliary space complexity: O(256), effectively O(1)

## Problem 9: Find the First Non-Repeating Character

**Problem:** Find the first character that appears exactly once.

Input:

```text
swiss
```

Output:

```text
w
```

### Solution

```c
#include <stdio.h>

int main()
{
    char str[] = "swiss";

    int freq[256] = {0};

    // First traversal: count frequencies
    for (int i = 0; str[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)str[i];
        freq[ch]++;
    }

    // Second traversal: find the first unique character
    for (int i = 0; str[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)str[i];

        if (freq[ch] == 1)
        {
            printf("First non-repeating character: %c", str[i]);
            return 0;
        }
    }

    printf("No non-repeating character found");

    return 0;
}
```

### Why Are Two Loops Needed?

1. The first loop calculates the frequency of every character.
2. The second loop preserves the original order and finds the first character whose frequency is one.

This is a common DSA pattern: **frequency calculation followed by an order-preserving scan**.

- Time complexity: O(n + 256), effectively O(n)
- Auxiliary space complexity: O(256), effectively O(1)

## Problem 10: Count the Number of Words in a Sentence

**Problem:** Count how many words are present in a sentence.

Input:

```text
I love learning C programming
```

Output:

```text
5
```

### Solution

```c
#include <stdio.h>
#include <ctype.h>

int countWords(char str[])
{
    int count = 0;
    int inWord = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (isspace((unsigned char)str[i]))
        {
            inWord = 0;
        }
        else if (inWord == 0)
        {
            count++;
            inWord = 1;
        }
    }

    return count;
}

int main()
{
    char str[] = "I love learning C programming";

    printf("Word count = %d", countWords(str));

    return 0;
}
```

### Why Use `inWord`?

Consider:

```text
I   love     C
```

There are multiple spaces between words. The program should not count every space as a separate word.

A word is counted only when the traversal moves from whitespace into a non-whitespace character. This also handles leading and trailing whitespace.

- Time complexity: O(n)
- Auxiliary space complexity: O(1)

## Problem 11: Check Whether a String Contains Only Digits

**Problem:** Check whether all characters are numeric digits.

Input:

```text
123456
```

Output:

```text
Contains only digits
```

### Solution

```c
#include <stdio.h>
#include <ctype.h>

int containsOnlyDigits(char str[])
{
    if (str[0] == '\0')
    {
        return 0;
    }

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)str[i]))
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    char str[] = "123456";

    if (containsOnlyDigits(str))
    {
        printf("Contains only digits");
    }
    else
    {
        printf("Contains non-digit characters");
    }

    return 0;
}
```

This checks whether every character is a digit from `0` to `9`. An empty string is treated as invalid for this problem.

- Time complexity: O(n)
- Auxiliary space complexity: O(1)

## Problem 12: Reverse the Words in a Sentence

**Problem:** Reverse the order of words, not the characters inside each word.

Input:

```text
I love programming
```

Output:

```text
programming love I
```

### Solution

```c
#include <stdio.h>
#include <string.h>

void reverseRange(char str[], int left, int right)
{
    while (left < right)
    {
        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;

        left++;
        right--;
    }
}

void reverseWords(char str[])
{
    int n = (int)strlen(str);

    // Step 1: Reverse the entire string
    reverseRange(str, 0, n - 1);

    // Step 2: Reverse each individual word
    int start = 0;

    for (int i = 0; i <= n; i++)
    {
        if (str[i] == ' ' || str[i] == '\0')
        {
            reverseRange(str, start, i - 1);
            start = i + 1;
        }
    }
}

int main()
{
    char str[] = "I love programming";

    reverseWords(str);

    printf("%s", str);

    return 0;
}
```

### Understand the Two Steps

Original string:

```text
I love programming
```

After reversing the entire string:

```text
gnimmargorp evol I
```

After reversing each individual word:

```text
programming love I
```

This solution expects words separated by single spaces. Handling repeated spaces, tabs, and other whitespace is a useful extension.

- Time complexity: O(n)
- Auxiliary space complexity: O(1)

---

# Part 11 – Additional Interview Practice Problems

Attempt these problems after understanding the examples above.

| Level | Problem | Key Concept |
|---|---|---|
| 1 | Convert lowercase to uppercase | Character manipulation |
| 1 | Convert uppercase to lowercase | Character manipulation |
| 1 | Count digits, letters, and spaces | `ctype.h` |
| 1 | Count a particular character | Traversal |
| 1 | Copy a string without `strcpy()` | Traversal |
| 1 | Compare strings without `strcmp()` | Character comparison |
| 2 | Find the most frequent character | Frequency array |
| 2 | Find the least frequent character | Frequency array |
| 2 | Remove a particular character | Read/write pointers |
| 2 | Check whether two strings are equal | Two-pointer traversal |
| 2 | Find the first repeated character | Frequency array |
| 2 | Check whether one string is a rotation of another | Concatenation and substring search |
| 2 | Check whether two strings are anagrams | Frequency counting |
| 3 | Find the longest word in a sentence | Word traversal |
| 3 | Find the longest common prefix | String comparison |
| 3 | Implement substring search | Nested traversal |
| 3 | Compress a string (`aaabbc` → `a3b2c1`) | Counting consecutive characters |
| 3 | Remove consecutive duplicate characters | Read/write pointers |
| 3 | Group anagrams | Sorting or frequency counting |
| 4 | Longest substring without repeating characters | Sliding window |
| 4 | Minimum window substring | Sliding window and frequency counting |
| 4 | Valid parentheses | Stack |
| 4 | Longest palindromic substring | Two pointers / expansion |
| 4 | Edit distance | Dynamic programming |

---

# Part 12 – Common Mistakes in C Strings

## Mistake 1: Forgetting the Null Terminator

Incorrect:

```c
char str[3] = {'H', 'i', '!'};
printf("%s", str);
```

This is not a null-terminated string. Printing it with `%s` can read beyond the array, causing undefined behavior.

Correct:

```c
char str[4] = {'H', 'i', '!', '\0'};
printf("%s", str);
```

## Mistake 2: Using a Destination Array Without Enough Capacity

Incorrect:

```c
char destination[5];

strcpy(destination, "Programming");
```

The destination is too small. This causes undefined behavior and can corrupt memory.

The destination must have enough capacity for all copied characters and the terminating null character.

## Mistake 3: Comparing Strings Using `==`

Incorrect for comparing string contents:

```c
if (str1 == str2)
{
    // Not a string-content comparison
}
```

Correct:

```c
if (strcmp(str1, str2) == 0)
{
    printf("Strings are equal");
}
```

## Mistake 4: Confusing `strlen()` with `sizeof()`

```c
char name[] = "Hello";
```

- `strlen(name)` returns `5`.
- `sizeof(name)` returns `6`.

## Mistake 5: Using `%s` to Read a Full Sentence

```c
scanf("%19s", name);
```

This reads only one word and stops at whitespace. Use `fgets()` when a full line is required.

## Mistake 6: Modifying a String Literal

Incorrect:

```c
char *str = "Hello";
str[0] = 'Y';
```

Modifying a string literal causes undefined behavior.

Correct:

```c
char str[] = "Hello";
str[0] = 'Y';
```

## Mistake 7: Forgetting to Add `\0` After Modifying a String

Whenever a string is built or modified manually, ensure that it ends with the null character.

For example:

```c
str[write] = '\0';
```

This line is essential in many string-manipulation problems.

---

# Part 13 – Mini Project: Student Name Analyzer

## Project Scenario

Create a program that accepts a student's full name and analyzes the entered text.

## Required Features

1. Read the full name.
2. Display the original name.
3. Count the total number of characters.
4. Count vowels and consonants.
5. Count words.
6. Display the name in uppercase.
7. Display the name in lowercase.
8. Display the reversed name.
9. Check whether the name is a palindrome.
10. Count the frequency of each character.

## Suggested Structure

Implement each operation as a separate function. Then combine the functions into a menu-driven program.

Possible function names:

```c
int findLength(const char str[]);
void countVowelsAndConsonants(const char str[]);
int countWords(const char str[]);
void convertToUpper(char str[]);
void convertToLower(char str[]);
void reverseString(char str[]);
int isPalindrome(const char str[]);
void printCharacterFrequency(const char str[]);
```

Pay attention to the difference between functions that only read a string and functions that modify it. Use a separate copy when the original input must be preserved.

---

# Part 14 – Recommended Learning Sequence

| Stage | Topics | Practice |
|---|---|---|
| 1 | String definition, null terminator, declaration, initialization, and memory | Character-array traversal |
| 2 | Input/output, `scanf()`, `fgets()`, `sizeof()`, and `strlen()` | Read and analyze a full name |
| 3 | `strcpy()`, `strcat()`, `strcmp()`, `strstr()`, and `strchr()` | Copy, join, compare, and search strings |
| 4 | `ctype.h`, functions, and manual implementations | Vowels, character conversion, and string length |
| 5 | Reverse, palindrome, word count, and frequency | Two pointers and frequency counting |
| 6 | Anagrams, duplicate removal, and first non-repeating character | Intermediate DSA problems |
| 7 | Reverse words, substring search, and compression | Advanced traversal |
| 8 | Sliding window and string interview problems | Longest substring without repetition |

## Five Essential Operations to Implement From Scratch

Before moving to advanced string DSA problems, make sure you can independently implement these operations without relying on the corresponding library functions:

1. Find string length without `strlen()`.
2. Reverse a string without a reverse library function.
3. Compare two strings without `strcmp()`.
4. Copy a string without `strcpy()`.
5. Check a palindrome without creating another string.

Once these operations are clear, move to anagrams, frequency counting, duplicate removal, and sliding-window problems.

---

# Final Revision – C Strings Quick Reference

## Important Concepts

| Concept | Remember |
|---|---|
| String | Character array ending with `\0` |
| String input | `fgets()` for a full line |
| String output | `printf("%s", str)` |
| String length | `strlen()` |
| Copy | `strcpy()` |
| Join | `strcat()` |
| Compare | `strcmp()` |
| Find a character | `strchr()` |
| Find a substring | `strstr()` |
| Uppercase | `toupper()` |
| Lowercase | `tolower()` |
| Character checks | `isalpha()`, `isdigit()`, `isalnum()`, `isspace()` |
| String header | `string.h` |
| Character header | `ctype.h` |

## Five Essential DSA Patterns

1. **Traversal:** Visit characters until `\0`.
2. **Two pointers:** Start at both ends and move inward.
3. **Frequency counting:** Track how many times each character occurs.
4. **Read/write pointers:** Read all characters and write only the required characters.
5. **Sliding window:** Maintain a moving range of characters to solve substring problems efficiently.

---

## Important C String Safety Reminders

- Every string used with string functions must be null-terminated.
- Always ensure the destination array has enough capacity before copying or appending.
- Use a field width with `scanf("%s", ...)` when reading into a fixed-size array.
- Prefer `fgets()` for full-line input.
- Do not modify string literals.
- Use `strcmp()` to compare string contents.
- Remember that `strlen()` excludes `\0`, while `sizeof()` on an array includes the storage for it.
- When using `ctype.h`, pass values representable as `unsigned char` (or `EOF`).
- A C string is byte-oriented; handling Unicode text requires additional encoding-aware logic.
