# C Programming: Structures, Unions and Enumerations

## 1. Learning outcomes

By the end of this lesson, you should be able to:

- Explain why arrays alone are not always enough to represent real-world data.
- Define a `struct`, declare structure variables, and access members.
- Work with arrays of structures and nested structures.
- Pass structures to functions and use pointers to structures.
- Explain how structure members occupy memory and why padding may exist.
- Define a `union` and distinguish its memory behaviour from a structure.
- Use an `enum` to represent a fixed set of named choices.
- Combine an `enum`, a `struct`, and a `union` in one practical design.

---

## 2. Why do we need these data types?

Imagine that we want to store information about one student:

- Roll number: `int`
- Name: character array
- Marks: `float`
- Attendance: `int`

We could create separate variables:

```c
int rollNo = 101;
char name[30] = "Aarav";
float marks = 87.5f;
int attendance = 92;
```

This works for one student. But what happens when we have 100 students?

We could create hundreds of separate variables, but managing them would become difficult. We could use arrays:

```c
int rollNo[100];
char name[100][30];
float marks[100];
int attendance[100];
```

This is possible, but the information for one student is spread across multiple arrays. We must always remember that index `i` in every array belongs to the same student.

A **structure** solves this by grouping related values of different data types into one logical record.

A **union** is useful when a value may be one of several different types, but only one of those values needs to be stored at a time.

An **enumeration** gives meaningful names to a fixed set of integer-like choices, such as `PENDING`, `APPROVED`, and `REJECTED`.

### A quick comparison

| Feature | `struct` | `union` | `enum` |
|---|---|---|---|
| Main purpose | Group related members | Share storage between alternative members | Name a set of integer constants |
| Can contain different member types? | Yes | Yes | Not applicable; enumerators are integer constants |
| Memory for values | Each member has its own storage | Members overlap in the same storage area | An enum object stores one enumerated value |
| Typical use | Student, employee, product | A value that can be an integer, float, or text depending on a tag | Status, menu choice, direction, state |

---

# Part A — Structures (`struct`)

## 3. What is a structure?

A **structure** is a user-defined data type that groups multiple variables, called *members*, under one name.

The members can have different data types.

For example, a student has an integer roll number, a character-array name, and floating-point marks. A structure allows us to keep these related members together.

### Basic syntax

```c
struct StructureName
{
    dataType member1;
    dataType member2;
    dataType member3;
};
```

Example:

```c
struct Student
{
    int rollNo;
    char name[30];
    float marks;
};
```

This statement defines a new structure type called `struct Student`. It describes the layout of a student record; it does not, by itself, create a variable.

### Important distinction

```c
struct Student
{
    int rollNo;
    char name[30];
    float marks;
};
```

The structure definition ends with a semicolon. Forgetting this semicolon is a common syntax error.

## 4. Declaring structure variables

Once the structure type has been defined, variables can be declared:

```c
struct Student s1;
struct Student s2;
```

We can also declare variables immediately after the closing brace:

```c
struct Student
{
    int rollNo;
    char name[30];
    float marks;
} s1, s2;
```

The first style is generally easier to read when the type will be reused in different parts of a program.

## 5. Accessing structure members: the dot (`.`) operator

Use the dot operator to access a member through a structure variable.

```c
#include <stdio.h>

struct Student
{
    int rollNo;
    char name[30];
    float marks;
};

int main(void)
{
    struct Student s1;

    s1.rollNo = 101;
    s1.marks = 87.5f;

    /* A character array cannot be assigned using = after declaration. */
    snprintf(s1.name, sizeof(s1.name), "%s", "Aarav");

    printf("Roll number: %d\n", s1.rollNo);
    printf("Name: %s\n", s1.name);
    printf("Marks: %.2f\n", s1.marks);

    return 0;
}
```

Output:

```text
Roll number: 101
Name: Aarav
Marks: 87.50
```

### Remember

- `s1.rollNo` accesses the `rollNo` member.
- `s1.name` accesses the name array.
- `s1.marks` accesses the marks member.
- Use `.` when you have a structure variable.

## 6. Initializing a structure

We can initialize all members when declaring the variable:

```c
struct Student s1 = {101, "Aarav", 87.5f};
```

The values are assigned in the order in which the members are declared:

1. `101` goes to `rollNo`.
2. `"Aarav"` initializes `name`.
3. `87.5f` goes to `marks`.

### Designated initializers

C99 introduced designated initializers. They let us specify member names explicitly:

```c
struct Student s1 = {
    .name = "Aarav",
    .marks = 87.5f,
    .rollNo = 101
};
```

This can make initialization easier to read. Members that are not specified are initialized to zero for an object initialized this way.

## 7. Taking input into a structure

```c
#include <stdio.h>

struct Student
{
    int rollNo;
    char name[30];
    float marks;
};

int main(void)
{
    struct Student s1;

    printf("Enter roll number: ");
    scanf("%d", &s1.rollNo);

    printf("Enter name: ");
    scanf("%29s", s1.name);

    printf("Enter marks: ");
    scanf("%f", &s1.marks);

    printf("\n--- Student Details ---\n");
    printf("Roll number: %d\n", s1.rollNo);
    printf("Name: %s\n", s1.name);
    printf("Marks: %.2f\n", s1.marks);

    return 0;
}
```

### Why is `&` used for some members but not for `name`?

- `scanf("%d", &s1.rollNo)` needs the address of the integer.
- `scanf("%f", &s1.marks)` needs the address of the float.
- For a character array, `s1.name` already converts to a pointer to its first element in this expression, so we do not write `&s1.name`.

`%29s` limits the input to 29 characters, leaving room for the terminating `'\0'` in the 30-character array. This example reads a single word. For a name containing spaces, use `fgets()`.

### Reading a full name with spaces

```c
#include <stdio.h>
#include <string.h>

struct Student
{
    int rollNo;
    char name[50];
    float marks;
};

int main(void)
{
    struct Student s1;

    printf("Enter roll number: ");
    scanf("%d", &s1.rollNo);

    /* Consume the newline left by scanf. */
    getchar();

    printf("Enter full name: ");
    if (fgets(s1.name, sizeof(s1.name), stdin) == NULL)
    {
        printf("Could not read the name.\n");
        return 1;
    }

    s1.name[strcspn(s1.name, "\n")] = '\0';

    printf("Enter marks: ");
    scanf("%f", &s1.marks);

    printf("\n%d | %s | %.2f\n", s1.rollNo, s1.name, s1.marks);

    return 0;
}
```

For production input handling, check the return values of input functions and handle invalid input. The example checks `fgets()` and keeps the input logic visible.

## 8. A structure groups a complete record

Consider an employee:

```c
struct Employee
{
    int id;
    char name[40];
    float salary;
    int experienceYears;
};
```

One `struct Employee` variable represents one employee. It can be passed around as a single unit instead of keeping separate variables synchronized.

This is the key benefit: **the data is grouped according to the real-world entity it represents.**

## 9. Array of structures

When we need multiple records, create an array of structure variables.

```c
#include <stdio.h>

struct Student
{
    int rollNo;
    char name[30];
    float marks;
};

int main(void)
{
    struct Student students[3] = {
        {101, "Aarav", 85.5f},
        {102, "Diya", 91.0f},
        {103, "Kabir", 78.0f}
    };

    for (int i = 0; i < 3; i++)
    {
        printf("\nStudent %d\n", i + 1);
        printf("Roll: %d\n", students[i].rollNo);
        printf("Name: %s\n", students[i].name);
        printf("Marks: %.2f\n", students[i].marks);
    }

    return 0;
}
```

### Understand the access expression

```c
students[1].marks
```

Read it in two steps:

1. `students[1]` selects the second structure in the array.
2. `.marks` selects its marks member.

Array indexes begin at zero, so `students[0]` is the first student.

### Practical task: Find the student with the highest marks

```c
#include <stdio.h>

struct Student
{
    int rollNo;
    char name[30];
    float marks;
};

int main(void)
{
    struct Student students[4] = {
        {101, "Aarav", 85.5f},
        {102, "Diya", 91.0f},
        {103, "Kabir", 78.0f},
        {104, "Meera", 95.0f}
    };

    int topperIndex = 0;

    for (int i = 1; i < 4; i++)
    {
        if (students[i].marks > students[topperIndex].marks)
        {
            topperIndex = i;
        }
    }

    printf("Topper: %s\n", students[topperIndex].name);
    printf("Roll number: %d\n", students[topperIndex].rollNo);
    printf("Marks: %.2f\n", students[topperIndex].marks);

    return 0;
}
```

Output:

```text
Topper: Meera
Roll number: 104
Marks: 95.00
```

This combines structures, arrays, loops, and comparison logic.

## 10. Nested structures

A structure can contain another structure as a member.

Suppose an employee has an address. The address itself contains a city and a PIN code.

```c
#include <stdio.h>

struct Address
{
    char city[30];
    int pinCode;
};

struct Employee
{
    int id;
    char name[30];
    struct Address address;
};

int main(void)
{
    struct Employee e1 = {
        501,
        "Riya",
        {"Delhi", 110001}
    };

    printf("Employee: %s\n", e1.name);
    printf("City: %s\n", e1.address.city);
    printf("PIN: %d\n", e1.address.pinCode);

    return 0;
}
```

Output:

```text
Employee: Riya
City: Delhi
PIN: 110001
```

### Understanding nested member access

```c
e1.address.city
```

- `e1` is the employee.
- `address` is the employee's address structure.
- `city` is a member inside that address.

Nested structures are useful when a real-world record contains smaller logical records, such as:

- Employee → Address
- Student → Date of Birth
- Order → Delivery Address
- Vehicle → Engine Details

## 11. Structures and functions

Structures can be passed to functions in two common ways.

### A. Pass by value

```c
#include <stdio.h>

struct Student
{
    int rollNo;
    float marks;
};

void displayStudent(struct Student s)
{
    printf("Roll: %d\n", s.rollNo);
    printf("Marks: %.2f\n", s.marks);
}

int main(void)
{
    struct Student s1 = {101, 88.5f};

    displayStudent(s1);

    return 0;
}
```

The function receives a copy of the structure. Changing `s` inside `displayStudent()` would not change `s1` in `main()`.

### B. Pass by pointer

Passing a pointer avoids copying the complete structure and allows the function to modify the original object.

```c
#include <stdio.h>

struct Student
{
    int rollNo;
    float marks;
};

void updateMarks(struct Student *s, float newMarks)
{
    s->marks = newMarks;
}

int main(void)
{
    struct Student s1 = {101, 75.0f};

    updateMarks(&s1, 92.5f);

    printf("Updated marks: %.2f\n", s1.marks);

    return 0;
}
```

Output:

```text
Updated marks: 92.50
```

### The arrow (`->`) operator

When we have a pointer to a structure, use `->` to access its members.

```c
s->marks
```

This is equivalent to:

```c
(*s).marks
```

Why are the parentheses required in `(*s).marks`? The dot operator has higher precedence than the unary `*` operator. Parentheses make it clear that we first dereference `s`, then access `marks`.

### Dot vs arrow

| Expression | Meaning |
|---|---|
| `student.marks` | Access a member through a structure variable |
| `ptr->marks` | Access a member through a pointer to a structure |
| `(*ptr).marks` | Same member access as `ptr->marks` |

## 12. Copying structures

If two variables have the same structure type, one structure can be assigned to another:

```c
struct Student
{
    int rollNo;
    char name[30];
    float marks;
};

int main(void)
{
    struct Student s1 = {101, "Aarav", 88.0f};
    struct Student s2;

    s2 = s1;

    printf("%d %s %.2f\n", s2.rollNo, s2.name, s2.marks);

    return 0;
}
```

Structure assignment copies the members, including the contents of array members.

However, this does **not** mean that every pointer inside the structure gets a separately allocated copy of the memory it points to. Pointer members are copied as pointer values (addresses).

### What is not allowed?

C does not provide built-in `==` or `!=` comparison for whole structures:

```c
/* Not valid C:
if (s1 == s2) { ... }
*/
```

Compare the members you care about individually.

## 13. Structure memory layout and padding

A structure stores all its members as part of one object, but the compiler may insert unused bytes called **padding** between members or at the end.

Why?

Some processors and data types have alignment requirements. The compiler can place members at addresses suitable for those requirements, which may improve access efficiency and satisfy the platform's rules.

Example:

```c
#include <stdio.h>
#include <stddef.h>

struct Sample
{
    char letter;
    int number;
    char flag;
};

int main(void)
{
    printf("Size of struct: %zu bytes\n", sizeof(struct Sample));
    printf("Offset of letter: %zu\n", offsetof(struct Sample, letter));
    printf("Offset of number: %zu\n", offsetof(struct Sample, number));
    printf("Offset of flag: %zu\n", offsetof(struct Sample, flag));

    return 0;
}
```

### Conceptual memory layout

The following is only an illustration. Actual sizes and offsets depend on the compiler and platform.

```text
struct Sample
+------------------------------+
| letter | padding | number    |
+------------------------------+
| flag   | possible tail padding|
+------------------------------+
```

### Important points

- `sizeof(struct Sample)` includes any padding.
- The C language does not promise one universal structure size for every machine.
- Do not hardcode an expected size based on one computer's output.
- `offsetof()` from `<stddef.h>` reports a member's offset in bytes.
- Reordering members can sometimes reduce padding, but verify with `sizeof()` on the target platform rather than assuming a particular result.
- Do not use `memcmp()` as a general way to test whether two structures are logically equal; padding bytes can make bytewise comparison misleading.

---

# Part B — Unions (`union`)

## 14. What is a union?

A **union** is a user-defined type in which all members share the same memory area.

In a structure, each member has its own storage. In a union, the members overlap.

### Syntax

```c
union UnionName
{
    dataType member1;
    dataType member2;
    dataType member3;
};
```

Example:

```c
union Data
{
    int number;
    float decimal;
    char character;
};
```

We can declare a variable:

```c
union Data value;
```

## 15. Structure vs union: the most important difference

Structure:

```c
struct Data
{
    int number;
    float decimal;
    char character;
};
```

Union:

```c
union Data
{
    int number;
    float decimal;
    char character;
};
```

The declarations look almost identical, but their memory behaviour is different.

### Structure memory idea

```text
struct Data
+-------------------+
| number            |
+-------------------+
| decimal           |
+-------------------+
| character         |
+-------------------+

Each member has its own storage.
```

### Union memory idea

```text
union Data
+-------------------+
|                   |
| shared memory     |
|                   |
+-------------------+
   number
   decimal
   character

All members begin at the same storage location.
```

A union must be large enough to hold its largest member, and its size may also include padding to satisfy alignment requirements.

## 16. Working with a union

```c
#include <stdio.h>

union Data
{
    int number;
    float decimal;
    char character;
};

int main(void)
{
    union Data value;

    value.number = 100;
    printf("Number: %d\n", value.number);

    value.decimal = 25.5f;
    printf("Decimal: %.2f\n", value.decimal);

    value.character = 'A';
    printf("Character: %c\n", value.character);

    return 0;
}
```

Each assignment stores a new value in the shared storage.

### Critical rule

Treat the member most recently written as the active member whose value you should use.

For example:

```c
value.number = 100;
value.decimal = 25.5f;
```

After writing `decimal`, do not assume that `number` still contains the earlier value `100`. The union members overlap; the old value is no longer preserved as an independent value.

Reading a different member from the one most recently written is not a portable way to convert between types. Do not teach a union as a type-conversion trick.

## 17. Demonstrating shared storage

```c
#include <stdio.h>

union Data
{
    int number;
    float decimal;
    char text[20];
};

int main(void)
{
    union Data value;

    printf("Size of int: %zu\n", sizeof(value.number));
    printf("Size of float: %zu\n", sizeof(value.decimal));
    printf("Size of text: %zu\n", sizeof(value.text));
    printf("Size of union: %zu\n", sizeof(value));

    return 0;
}
```

The union size is sufficient for its largest member and may be larger due to alignment. It is not the sum of all member sizes.

Compare this with a structure containing the same three members:

```c
#include <stdio.h>

struct Data
{
    int number;
    float decimal;
    char text[20];
};

int main(void)
{
    printf("Structure size: %zu\n", sizeof(struct Data));
    return 0;
}
```

The structure requires storage for all three members (plus any padding). The union overlays their storage.

## 18. When should we use a union?

A union is useful when a program needs to store one value from a set of alternatives, and only one alternative is active at a time.

Examples:

- A sensor reading may be an integer, a decimal number, or a text message.
- A message may contain one of several payload formats.
- A token in a parser may hold an integer value or a floating-point value.
- Embedded software may use a compact representation for alternative data.

Do not use a union merely because it appears to save memory. First make sure the program can reliably track which member is currently meaningful.

---

# Part C — Enumerations (`enum`)

## 19. What is an enum?

An **enumeration** is a user-defined type that gives names to a set of integer constants.

Suppose an order can have one of these states:

- Pending
- Confirmed
- Shipped
- Delivered
- Cancelled

We could store arbitrary integers such as `0`, `1`, `2`, `3`, and `4`. But a number alone does not explain what it represents.

An enum gives those values meaningful names.

### Syntax

```c
enum EnumName
{
    VALUE1,
    VALUE2,
    VALUE3
};
```

Example:

```c
enum OrderStatus
{
    PENDING,
    CONFIRMED,
    SHIPPED,
    DELIVERED,
    CANCELLED
};
```

## 20. How enum values are assigned

By default, the first enumerator has value `0`, and each following enumerator increases by one.

```c
enum OrderStatus
{
    PENDING,    /* 0 */
    CONFIRMED,  /* 1 */
    SHIPPED,    /* 2 */
    DELIVERED,  /* 3 */
    CANCELLED   /* 4 */
};
```

We can print the integer values:

```c
#include <stdio.h>

enum OrderStatus
{
    PENDING,
    CONFIRMED,
    SHIPPED,
    DELIVERED,
    CANCELLED
};

int main(void)
{
    enum OrderStatus status = SHIPPED;

    printf("Status value: %d\n", (int)status);

    return 0;
}
```

Output:

```text
Status value: 2
```

An enum is not automatically printed as the word `SHIPPED`. Its enumerator is an integer constant; for readable output, we can use `switch` or a lookup table.

## 21. Assigning custom enum values

We can explicitly assign values:

```c
enum ErrorCode
{
    SUCCESS = 0,
    FILE_NOT_FOUND = 10,
    PERMISSION_DENIED = 20,
    NETWORK_ERROR = 30
};
```

Explicit values are useful when values must match an external protocol, file format, API, or existing set of constants.

After an explicitly assigned value, an unassigned enumerator normally gets the previous enumerator's value plus one:

```c
enum Example
{
    FIRST = 5,
    SECOND,      /* 6 */
    THIRD = 20,
    FOURTH       /* 21 */
};
```

Enumerator values do not have to be consecutive or unique. In ordinary application code, prefer unique values unless there is a clear reason otherwise.

## 22. Using enum with switch

```c
#include <stdio.h>

enum TrafficLight
{
    RED,
    YELLOW,
    GREEN
};

int main(void)
{
    enum TrafficLight signal = GREEN;

    switch (signal)
    {
        case RED:
            printf("Stop\n");
            break;

        case YELLOW:
            printf("Get ready\n");
            break;

        case GREEN:
            printf("Go\n");
            break;

        default:
            printf("Invalid signal\n");
    }

    return 0;
}
```

This is clearer than writing `if (signal == 0)` or `if (signal == 1)` throughout the program.

## 23. Displaying enum names

An enum value is stored as an integer-like value; it does not contain its source-code spelling. One approach is to use a function with `switch`:

```c
#include <stdio.h>

enum OrderStatus
{
    PENDING,
    CONFIRMED,
    SHIPPED,
    DELIVERED,
    CANCELLED
};

const char *getStatusName(enum OrderStatus status)
{
    switch (status)
    {
        case PENDING:   return "Pending";
        case CONFIRMED: return "Confirmed";
        case SHIPPED:   return "Shipped";
        case DELIVERED: return "Delivered";
        case CANCELLED:return "Cancelled";
        default:        return "Unknown";
    }
}

int main(void)
{
    enum OrderStatus status = SHIPPED;

    printf("Order status: %s\n", getStatusName(status));

    return 0;
}
```

Output:

```text
Order status: Shipped
```

A lookup array is another option when the values are contiguous and validated before indexing. A `switch` is safer when values are sparse or may not be valid array indexes.

## 24. Where enums are useful

Enums make code easier to understand when a variable should represent one choice from a known set.

Examples:

- Traffic light: `RED`, `YELLOW`, `GREEN`
- User role: `ADMIN`, `EDITOR`, `VIEWER`
- Order status: `PENDING`, `SHIPPED`, `DELIVERED`
- Direction: `NORTH`, `SOUTH`, `EAST`, `WEST`
- Menu option: `ADD`, `UPDATE`, `DELETE`, `EXIT`

The names communicate intent and reduce unexplained numeric values (often called *magic numbers*).

---

# Part D — Combining struct, union and enum

## 25. A real-world pattern: a tagged union

A union can hold different kinds of data, but the union alone does not tell us which member is currently meaningful.

A common solution is to keep an enum tag beside the union. The enum records which kind of value is active.

This pattern is called a **tagged union** or **discriminated union**.

### Scenario: sensor reading

A sensor can report one of three kinds of readings:

1. An integer reading.
2. A decimal reading.
3. A text message.

We can model this with an enum, a union, and a structure.

```c
#include <stdio.h>

enum SensorType
{
    SENSOR_INTEGER,
    SENSOR_DECIMAL,
    SENSOR_TEXT
};

union SensorValue
{
    int integerValue;
    float decimalValue;
    char textValue[30];
};

struct SensorReading
{
    int sensorId;
    enum SensorType type;
    union SensorValue value;
};

int main(void)
{
    struct SensorReading reading;

    reading.sensorId = 501;
    reading.type = SENSOR_DECIMAL;
    reading.value.decimalValue = 26.75f;

    printf("Sensor ID: %d\n", reading.sensorId);

    switch (reading.type)
    {
        case SENSOR_INTEGER:
            printf("Integer reading: %d\n",
                   reading.value.integerValue);
            break;

        case SENSOR_DECIMAL:
            printf("Decimal reading: %.2f\n",
                   reading.value.decimalValue);
            break;

        case SENSOR_TEXT:
            printf("Text reading: %s\n",
                   reading.value.textValue);
            break;

        default:
            printf("Unknown sensor type\n");
    }

    return 0;
}
```

Output:

```text
Sensor ID: 501
Decimal reading: 26.75
```

### Understand the three roles

| Type | Role in this program |
|---|---|
| `enum SensorType` | Identifies which kind of sensor value is active |
| `union SensorValue` | Provides shared storage for the alternative values |
| `struct SensorReading` | Groups the sensor ID, type tag, and value into one record |

### Why does the tag matter?

Suppose we assign:

```c
reading.type = SENSOR_TEXT;
```

Then we should store and read `reading.value.textValue`, not `integerValue` or `decimalValue`.

The enum tag and the union member must remain consistent. The compiler does not automatically enforce this relationship; the program's logic must maintain it.

---

# Part E — Practical programs

## 26. Practical 1: Student record system

This example combines a structure, an enum, an array of structures, and a function.

```c
#include <stdio.h>

enum StudentStatus
{
    ACTIVE,
    INACTIVE
};

struct Student
{
    int rollNo;
    char name[30];
    float marks;
    enum StudentStatus status;
};

const char *getStudentStatus(enum StudentStatus status)
{
    switch (status)
    {
        case ACTIVE:
            return "Active";

        case INACTIVE:
            return "Inactive";

        default:
            return "Unknown";
    }
}

void displayStudent(struct Student s)
{
    printf("\nRoll number: %d\n", s.rollNo);
    printf("Name: %s\n", s.name);
    printf("Marks: %.2f\n", s.marks);
    printf("Status: %s\n", getStudentStatus(s.status));
}

int main(void)
{
    struct Student students[3] = {
        {101, "Aarav", 85.5f, ACTIVE},
        {102, "Diya", 91.0f, ACTIVE},
        {103, "Kabir", 62.0f, INACTIVE}
    };

    for (int i = 0; i < 3; i++)
    {
        displayStudent(students[i]);
    }

    return 0;
}
```

### Concepts used

- `struct Student` groups each student's information.
- `enum StudentStatus` avoids storing unexplained status numbers.
- `students[3]` stores multiple records.
- `displayStudent()` accepts one structure by value.
- `getStudentStatus()` converts the enum value into readable text.

## 27. Practical 2: Product category

```c
#include <stdio.h>

enum Category
{
    ELECTRONICS,
    CLOTHING,
    GROCERY
};

struct Product
{
    int id;
    char name[30];
    float price;
    enum Category category;
};

const char *getCategoryName(enum Category category)
{
    switch (category)
    {
        case ELECTRONICS: return "Electronics";
        case CLOTHING:    return "Clothing";
        case GROCERY:     return "Grocery";
        default:          return "Unknown";
    }
}

int main(void)
{
    struct Product p1 = {
        201,
        "Keyboard",
        1299.0f,
        ELECTRONICS
    };

    printf("Product ID: %d\n", p1.id);
    printf("Name: %s\n", p1.name);
    printf("Price: %.2f\n", p1.price);
    printf("Category: %s\n", getCategoryName(p1.category));

    return 0;
}
```

This is a common pattern in applications: a structure stores an entity, and an enum stores one of its controlled classifications.

## 28. Practical 3: Menu-driven calculator using enum

```c
#include <stdio.h>

enum Operation
{
    ADD = 1,
    SUBTRACT,
    MULTIPLY,
    DIVIDE
};

int main(void)
{
    int choice;
    double a, b;

    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("Choose an operation: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Enter two numbers: ");

    if (scanf("%lf %lf", &a, &b) != 2)
    {
        printf("Invalid numbers.\n");
        return 1;
    }

    enum Operation operation = (enum Operation)choice;

    switch (operation)
    {
        case ADD:
            printf("Result: %.2f\n", a + b);
            break;

        case SUBTRACT:
            printf("Result: %.2f\n", a - b);
            break;

        case MULTIPLY:
            printf("Result: %.2f\n", a * b);
            break;

        case DIVIDE:
            if (b == 0.0)
                printf("Cannot divide by zero.\n");
            else
                printf("Result: %.2f\n", a / b);
            break;

        default:
            printf("Invalid operation.\n");
    }

    return 0;
}
```

The cast does not validate the value. The `default` branch handles values that do not match one of the declared operations.

---

# Part F — `typedef` with structures, unions and enums

## 29. Why use `typedef`?

Without `typedef`, we write:

```c
struct Student s1;
```

With `typedef`, we can create a shorter alias:

```c
typedef struct Student
{
    int rollNo;
    char name[30];
    float marks;
} Student;
```

Now we can declare:

```c
Student s1;
```

The alias does not create a different structure layout; it gives the existing type a convenient name.

### `typedef` with a union

```c
typedef union
{
    int integerValue;
    float decimalValue;
} Number;

int main(void)
{
    Number n;
    n.integerValue = 100;
    return 0;
}
```

### `typedef` with an enum

```c
typedef enum
{
    LOW,
    MEDIUM,
    HIGH
} Priority;

int main(void)
{
    Priority taskPriority = HIGH;
    return 0;
}
```

`typedef` is optional. First understand the type itself; then use `typedef` when it improves readability.

---

# Part G — Common mistakes and important rules

## 30. Common structure mistakes

### Mistake 1: Forgetting the semicolon

```c
struct Student
{
    int rollNo;
}  /* Missing semicolon */
```

Correct:

```c
struct Student
{
    int rollNo;
};
```

### Mistake 2: Using the wrong operator

```c
struct Student *ptr;

/* Wrong:
ptr.rollNo = 101;
*/

/* Correct: */
ptr->rollNo = 101;
```

The pointer must point to a valid `struct Student` object before dereferencing it.

### Mistake 3: Assigning a character array with `=`

```c
struct Student
{
    char name[30];
};

struct Student s1;

/* Not valid:
s1.name = "Aarav";
*/
```

Use initialization at declaration, `strcpy()` with a sufficiently large destination, or a bounded function such as `snprintf()`:

```c
snprintf(s1.name, sizeof(s1.name), "%s", "Aarav");
```

### Mistake 4: Confusing a structure definition with a variable

```c
struct Student
{
    int rollNo;
};

/* The definition above does not declare s1. */
struct Student s1;
```

### Mistake 5: Assuming structure size is the sum of member sizes

Padding may be inserted. Check with `sizeof()` on the actual target platform.

## 31. Common union mistakes

- Assuming all union members hold independent values.
- Reading a member as though it still contains an earlier value after another member has been written.
- Treating a union as a portable way to convert between unrelated types.
- Forgetting to track which member is active.
- Assuming `sizeof(union)` is always exactly the size of its largest member; alignment can add padding.

## 32. Common enum mistakes

- Assuming the first enumerator starts at `1`; by default it starts at `0`.
- Assuming `printf()` prints the enumerator's name automatically.
- Assuming enum values must be consecutive or unique.
- Using an enum value as an array index without validating it.
- Assuming an enum has a fixed size on every compiler and platform.

---

# Part H — Practice exercises

Try solving these before looking at the suggested solutions.

## 33. Exercise 1: Employee details

Create a structure `Employee` with:

- `id`
- `name`
- `salary`

Create one employee, initialize its values, and print all details.

### Suggested solution

```c
#include <stdio.h>

struct Employee
{
    int id;
    char name[30];
    float salary;
};

int main(void)
{
    struct Employee e1 = {501, "Riya", 45000.0f};

    printf("ID: %d\n", e1.id);
    printf("Name: %s\n", e1.name);
    printf("Salary: %.2f\n", e1.salary);

    return 0;
}
```

## 34. Exercise 2: Three students and their average

Create an array of three students. Store their roll number, name, and marks. Print each student's details and calculate the class average.

### Suggested solution

```c
#include <stdio.h>

struct Student
{
    int rollNo;
    char name[30];
    float marks;
};

int main(void)
{
    struct Student students[3] = {
        {101, "Aarav", 80.0f},
        {102, "Diya", 90.0f},
        {103, "Kabir", 70.0f}
    };

    float total = 0.0f;

    for (int i = 0; i < 3; i++)
    {
        printf("%d %s %.2f\n",
               students[i].rollNo,
               students[i].name,
               students[i].marks);

        total += students[i].marks;
    }

    printf("Average: %.2f\n", total / 3);

    return 0;
}
```

## 35. Exercise 3: Book category using enum

Create an enum with `FICTION`, `SCIENCE`, and `HISTORY`. Store a book's title and category in a structure. Print the category as readable text using `switch`.

### Suggested solution

```c
#include <stdio.h>

enum BookCategory
{
    FICTION,
    SCIENCE,
    HISTORY
};

struct Book
{
    char title[40];
    enum BookCategory category;
};

int main(void)
{
    struct Book book = {"The Time Machine", SCIENCE};

    printf("Book: %s\n", book.title);

    switch (book.category)
    {
        case FICTION:
            printf("Category: Fiction\n");
            break;

        case SCIENCE:
            printf("Category: Science\n");
            break;

        case HISTORY:
            printf("Category: History\n");
            break;

        default:
            printf("Category: Unknown\n");
    }

    return 0;
}
```

## 36. Exercise 4: Union experiment

Create a union with an integer, a float, and a character. Assign a value to one member and print that same member. Then assign a value to another member and print the new active member.

Also print `sizeof` the union and compare it with the sum of the member sizes.

### Suggested solution

```c
#include <stdio.h>

union Data
{
    int number;
    float decimal;
    char character;
};

int main(void)
{
    union Data value;

    value.number = 500;
    printf("Integer: %d\n", value.number);

    value.decimal = 12.5f;
    printf("Float: %.2f\n", value.decimal);

    value.character = 'Z';
    printf("Character: %c\n", value.character);

    printf("Union size: %zu\n", sizeof(value));

    return 0;
}
```

Only read the member most recently assigned.

## 37. Exercise 5: Tagged union

Design a structure that stores:

- A record ID.
- An enum identifying whether the payload is an integer or a decimal.
- A union containing either an integer or a decimal.

Use `switch` to print the correct member based on the enum tag.

### Challenge extension

Add a third option for a text message. Make sure the tag and the union member always match.

---

# Part I — Quick revision

## 38. One-minute revision table

| Concept | Key point | Operator / example |
|---|---|---|
| Structure | Each member has its own storage | `struct Student s1;` |
| Structure member | Access through a structure variable | `s1.marks` |
| Structure pointer | Access through a pointer | `ptr->marks` |
| Array of structures | Store multiple records | `students[i].marks` |
| Nested structure | A structure inside another structure | `e1.address.city` |
| Union | All members share storage | `union Data value;` |
| Enum | Names for integer constants | `enum Status { PENDING, DONE };` |
| `typedef` | Creates a type alias | `typedef struct ... Student;` |
| Padding | Compiler may add alignment bytes | `sizeof(struct Student)` |

## 39. Questions to check your understanding

1. Why is a structure more suitable than separate variables when representing a student?
2. Does defining a structure automatically create a variable?
3. What is the difference between `.` and `->`?
4. Can an array of structures be created?
5. Can one structure contain another structure?
6. What is structure padding?
7. Why can two structures with identical members have different sizes on different platforms?
8. What is the main memory difference between a structure and a union?
9. Can all union members preserve independent values at the same time?
10. Why should a program track the active union member?
11. What is the default value of the first enum constant?
12. Does `printf()` print an enum's name automatically?
13. What problem does `typedef` solve?
14. What is a tagged union?
15. Why is an enum a useful tag for a union?

## 40. Final mental model

Think about the three types this way:

- **`struct` — group:** Keep related pieces of information together. A student has a roll number, name, and marks.
- **`union` — share:** Reserve one memory area for alternatives when only one alternative is active at a time.
- **`enum` — name:** Give meaningful names to a controlled set of choices, rather than scattering unexplained numbers through the program.

When these types are combined, C can represent practical records and alternative data formats in a clear, organized way.
