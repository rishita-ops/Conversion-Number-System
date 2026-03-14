# DSA — Number Base Converter

A comprehensive C++ menu-driven program that performs **all 12 possible conversions** between the four primary number bases used in computing — **Decimal (Base 10)**, **Binary (Base 2)**, **Octal (Base 8)**, and **Hexadecimal (Base 16)**. The implementation demonstrates string-based number building, Horner's method for base parsing, ASCII arithmetic for hex digit mapping, and a clean hub-and-spoke architectural pattern where every indirect conversion routes through decimal as an intermediate step.

---

## Problem Statement

Given a number in any one of four bases, convert it to any other base.

**Example Interaction:**
```
Menu:
1.  Decimal to Binary
2.  Decimal to Octal
3.  Decimal to Hexadecimal
4.  Binary to Decimal
5.  Binary to Octal
6.  Binary to Hexadecimal
7.  Octal to Decimal
8.  Octal to Binary
9.  Octal to Hexadecimal
10. Hexadecimal to Decimal
11. Hexadecimal to Binary
12. Hexadecimal to Octal
Enter your choice: 3

Enter a decimal number: 255
Hexadecimal: FF
```

---

## The Code Architecture — Decimal as the Hub

The 12 conversions are not implemented independently. The program uses **decimal as a universal intermediate**:

```
Binary  ──┐                    ┌── Binary
Octal   ──┼──→  Decimal Hub ──┼── Octal
Hex     ──┘                    └── Hex
```

**Direct conversions (4):** Any base → Decimal (Cases 4, 7, 10)
**Indirect conversions (8):** Any non-decimal base → Decimal → Target base (Cases 1-3, 5-6, 8-9, 11-12)

This means every case uses at most two operations — one parse and one format — rather than 12 distinct algorithms. The architecture is simple, correct, and maintainable. The trade-off is a minor redundancy in the indirect paths, which could be eliminated by extracting the shared logic into helper functions.

---

## The Two Core Operations

### Operation 1 — Parsing: Any Base → Decimal (Horner's Method)

All three parsers (binary, octal, hex) use the same underlying technique — **Horner's method** — though it is not named in the code:

```cpp
// Binary parser (Cases 4, 5, 6)
for(int i = 0; i < binary.size(); i++)
    decimal = decimal * 2 + (binary[i] - '0');

// Octal parser (Cases 7, 8, 9)
for(int i = 0; i < octal.size(); i++)
    decimal = decimal * 8 + (octal[i] - '0');
```

**How Horner's Method works:**

Instead of computing `d_n × base^n + d_(n-1) × base^(n-1) + ...` with powers, it restructures as:

```
((d_0 × base + d_1) × base + d_2) × base + d_3 ...
```

Left to right, one multiply and one add per digit — no exponentiation, no index math.

**Example — Binary `"1011"` → Decimal:**
```
Start:  decimal = 0
i=0:    decimal = 0 × 2 + 1 = 1
i=1:    decimal = 1 × 2 + 0 = 2
i=2:    decimal = 2 × 2 + 1 = 5
i=3:    decimal = 5 × 2 + 1 = 11   ✅
```

---

### Operation 2 — Formatting: Decimal → Any Base (Repeated Division)

All three formatters use the same repeated division approach:

```cpp
// Binary formatter (Case 1)
while(n > 0)
{
    binary = to_string(n % 2) + binary;  // prepend remainder
    n /= 2;
}
```

At each step, `n % base` gives the next digit (least significant first), and `n /= base` removes that digit. Prepending each remainder builds the result in the correct most-significant-first order.

**Example — Decimal `13` → Binary:**
```
13 % 2 = 1  → prepend → "1"
 6 % 2 = 0  → prepend → "01"
 3 % 2 = 1  → prepend → "101"
 1 % 2 = 1  → prepend → "1101"   ✅
```

---

### The Hex Special Case — ASCII Arithmetic

Hexadecimal output requires mapping remainders 10–15 to letters `A`–`F`:

```cpp
int rem = n % 16;
if(rem < 10)
    hexadecimal = to_string(rem) + hexadecimal;
else
    hexadecimal = char(rem - 10 + 'A') + hexadecimal;
```

`rem - 10 + 'A'` uses ASCII arithmetic — `'A'` is ASCII 65, so:
- `rem = 10` → `char(0 + 65)` = `'A'`
- `rem = 11` → `char(1 + 65)` = `'B'`
- `rem = 15` → `char(5 + 65)` = `'F'`

The hex **input** parser (Cases 10, 11, 12) performs the reverse and correctly handles both uppercase and lowercase:

```cpp
if(ch >= '0' && ch <= '9')      decimal = decimal*16 + (ch - '0');
else if(ch >= 'A' && ch <= 'F') decimal = decimal*16 + (ch - 'A' + 10);
else if(ch >= 'a' && ch <= 'f') decimal = decimal*16 + (ch - 'a' + 10);
```

This is the only case in the program with **case-insensitive input handling** — binary and octal inputs have no equivalent digit validation.

---

## All 12 Conversion Paths

| Case | Conversion | Method |
|------|------------|--------|
| 1  | Decimal → Binary      | Repeated division by 2, prepend remainders |
| 2  | Decimal → Octal       | Repeated division by 8, prepend remainders |
| 3  | Decimal → Hexadecimal | Repeated division by 16, hex digit mapping |
| 4  | Binary → Decimal      | Horner's method, base 2 |
| 5  | Binary → Octal        | Binary→Decimal (Horner) + Decimal→Octal |
| 6  | Binary → Hexadecimal  | Binary→Decimal (Horner) + Decimal→Hex |
| 7  | Octal → Decimal       | Horner's method, base 8 |
| 8  | Octal → Binary        | Octal→Decimal (Horner) + Decimal→Binary |
| 9  | Octal → Hexadecimal   | Octal→Decimal (Horner) + Decimal→Hex |
| 10 | Hexadecimal → Decimal | Horner's method, base 16, case-insensitive |
| 11 | Hexadecimal → Binary  | Hex→Decimal (Horner) + Decimal→Binary |
| 12 | Hexadecimal → Octal   | Hex→Decimal (Horner) + Decimal→Octal |

---

## Dry Runs

### Case 3 — Decimal to Hexadecimal: `n = 255`

| Step | `n` | `n % 16` | `rem` | Digit | `hexadecimal` |
|------|-----|----------|-------|-------|---------------|
| 1    | 255 | 15       | 15    | `F`   | `"F"` |
| 2    | 15  | 15       | 15    | `F`   | `"FF"` |
| 3    | 0   | —        | —     | exit  | `"FF"` |

**Output:** `Hexadecimal: FF` ✅

---

### Case 6 — Binary to Hexadecimal: `"11111111"`

**Step 1 — Binary → Decimal (Horner):**
```
0→1→3→7→15→31→63→127→255
```

**Step 2 — Decimal → Hexadecimal (same as Case 3):**
```
Output: Hexadecimal: FF ✅
```

---

### Case 10 — Hexadecimal to Decimal: `"1F"`

| `i` | `ch` | Range | `decimal` computation | `decimal` |
|-----|------|-------|-----------------------|-----------|
| 0   | `1`  | `'0'-'9'` | `0*16 + (1-'0') = 1` | 1 |
| 1   | `F`  | `'A'-'F'` | `1*16 + ('F'-'A'+10) = 16+15` | **31** |

**Output:** `Decimal: 31` ✅

---

## ⚠️ Critical Bug — Zero Input Produces Empty Output

All formatting loops use `while(n > 0)`:

```cpp
while(n > 0)
{
    binary = to_string(n % 2) + binary;
    n /= 2;
}
```

If the user enters `0`, this loop **never executes** — the result string remains `""` (empty). The program prints a blank line with no digits, which is incorrect. The correct output for `0` in any base is `"0"`.

**Affected cases:** 1, 2, 3, 5, 6, 8, 9, 11, 12 — every case that uses the formatting loop.

**Fix:** Add a guard before each formatting loop:

```cpp
if(n == 0) { cout << "Binary: 0" << endl; break; }
```

Or more elegantly, initialize the result string to `"0"` and only enter the loop if `n > 0`:

```cpp
string binary = "0";
while(n > 0)
{
    binary = to_string(n % 2) + binary;  // overrides "0" on first iteration
    n /= 2;
}
```

Wait — that approach is incorrect as it would leave `"0"` as a prefix. The cleanest fix is:

```cpp
if(n == 0) binary = "0";
while(n > 0) { binary = to_string(n%2) + binary; n /= 2; }
```

---

## ⚠️ Performance Note — String Prepending is O(n²)

The repeated prepend pattern:

```cpp
binary = to_string(n % 2) + binary;
```

creates a **new string object on every iteration** — copying all existing characters each time. For a `k`-digit result this is `O(1 + 2 + ... + k) = O(k²)` string operations.

The standard fix is to **append** and **reverse**:

```cpp
while(n > 0)
{
    binary += to_string(n % 2);   // O(1) amortized append
    n /= 2;
}
reverse(binary.begin(), binary.end());   // O(k) single reverse
```

Total: O(k) instead of O(k²). For typical integer inputs this difference is imperceptible — but the pattern matters at scale and in interviews.

---

## Edge Cases and Limitations

| Scenario | Behavior |
|----------|----------|
| Input `0` for any conversion | ⚠️ Empty output — bug described above |
| Negative decimal input | ⚠️ `while(n > 0)` loop skipped — empty output |
| Invalid binary digit (e.g. `"102"`) | ⚠️ `'2' - '0' = 2` treated as valid — silently wrong result |
| Invalid octal digit (e.g. `"89"`) | ⚠️ `'9' - '0' = 9` treated as valid — silently wrong result |
| Lowercase hex input (`"ff"`) | ✅ Handled — `'a'-'f'` branch covers it |
| Uppercase hex input (`"FF"`) | ✅ Handled — `'A'-'F'` branch covers it |
| Mixed case hex (`"fF"`) | ✅ Handled — both branches active |
| Invalid hex character (e.g. `"GH"`) | ⚠️ Falls through all three conditions — decimal unchanged, silently wrong |
| Choice outside 1–12 | ✅ `default` case prints `"Invalid choice!"` |
| Very large decimal input | ⚠️ `int` overflow for values > 2,147,483,647 — use `long long` |

---

## Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| Parsing (Horner's method) | O(d) — d = number of input digits | O(1) |
| Formatting (repeated division) | O(k²) — k = output digits, due to string prepend | O(k) for result string |
| Formatting (append + reverse) | O(k) — optimal | O(k) for result string |
| Full conversion (indirect) | O(d + k²) | O(k) |

---

## What Each Base Represents

| Base | Name | Digits | Used In |
|------|------|--------|---------|
| 2  | Binary      | 0, 1 | CPU instruction sets, memory addressing, bitwise ops |
| 8  | Octal       | 0–7  | Unix file permissions (`chmod 755`), legacy systems |
| 10 | Decimal     | 0–9  | Human-readable numbers, everyday arithmetic |
| 16 | Hexadecimal | 0–9, A–F | Memory addresses, color codes (`#FF5733`), byte representation |

---

## Repository Structure

```
DSA-Number-Base-Converter/
│
├── base_converter.cpp      # Main C++ implementation (all 12 conversions)
└── README.md               # Project documentation
```

---

## How to Compile and Run

**Prerequisites:** GCC / G++

```bash
# Clone the repository
git clone https://github.com/rishita-ops/DSA-Number-Base-Converter.git
cd DSA-Number-Base-Converter

# Compile
g++ base_converter.cpp -o base_converter

# Run
./base_converter
```

**On Windows:**
```bash
g++ base_converter.cpp -o base_converter.exe
base_converter.exe
```

---

## Key Concepts Covered

- **Horner's method** — efficient base-N string parsing via repeated multiply-and-add, left to right
- **Repeated division** — extracting digits of a number in a target base by modulo and integer division
- **String prepending** — building a result in most-significant-first order; and why appending + reversing is faster
- **ASCII arithmetic** — mapping `rem - 10 + 'A'` to produce hex letter digits without lookup tables
- **Case-insensitive character parsing** — handling `A-F` and `a-f` in separate branches
- **Hub-and-spoke architecture** — routing all indirect conversions through decimal as an intermediate
- **`while(n > 0)` zero input bug** — understanding the edge case that breaks all formatting loops
- **Switch-case with scoped blocks** — using `{}` inside `case` to declare local variables safely
- **`bits/stdc++.h`** — the only headers actually needed are `<iostream>` and `<string>`

---

## Why This Program Matters in DSA and Systems Programming

| Concept | Connection |
|---------|------------|
| Bitwise operations | Binary representation is the mental model behind `&`, `\|`, `^`, `<<`, `>>` |
| Memory addressing | Hex is the standard notation for memory addresses and pointers |
| Unix permissions | Octal encodes read/write/execute bits (`chmod 755 = 111 101 101` in binary) |
| Color codes | Web colors like `#FF5733` are hex-encoded RGB byte values |
| LeetCode #504 (Base 7) | Generalized version of the repeated division formatter in this code |
| LeetCode #405 (Convert to Hex) | Hex formatter with negative number handling — direct extension |
| LeetCode #67 (Add Binary) | Operates on binary strings — the parsing step here is the prerequisite |
| Number theory | Every base conversion is fundamentally an application of the division algorithm |

---

## Contributing

Contributions are welcome. Consider adding:
- A **zero input fix** across all formatting cases
- **Input validation** — reject invalid digits for binary (`>1`) and octal (`>7`)
- **Negative number support** using two's complement for binary
- **`long long` support** for large number inputs
- An **append + reverse** version of all formatters for O(k) performance
- A **generalized base converter** that takes the source and target base as parameters
- Implementations in Python, Java, or JavaScript

```bash
git checkout -b feature/your-feature
git commit -m "Add: your feature description"
git push origin feature/your-feature
# Then open a Pull Request
```

---

## License

This project is open-source and available under the [MIT License](LICENSE).

---

*Part of a structured DSA practice series — fundamentals, done right.*
