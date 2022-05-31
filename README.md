# CS112 — Programming 1: Assignment 4

Two C++ console applications covering user authentication with file-based storage and a multi-feature text file editor.

---

## Programs

### 1. Login Application
**File**: `login_application.cpp`  
**Language**: C++

A terminal-based authentication system supporting account creation, login, and password management, backed by a plain-text file (`testuu.txt`).

**How it works:**
- **Register**: User provides a name, a unique alphanumeric user ID, password, email (regex-validated), and mobile number
- **Password validation**: Enforces minimum 8 characters with uppercase, lowercase, digit, and special character requirements using `std::regex`
- **Password storage**: Passwords are obfuscated using a Caesar cipher shift before being written to file
- **Login**: Reads stored records, applies the same Caesar shift to the entered password, and compares — 3 attempts allowed before lockout
- **Change password**: Requires successful login first, then validates and stores the new password
- User records are stored as CSV lines: `userID, name, email, mobile, password`

**Compile & Run:**
```bash
g++ login_application.cpp -o login_app
./login_app
```

---

### 2. Text Editor Application
**File**: `text_editor.cpp`  
**Language**: C++

A console-based text file editor with 14 editing operations.

**How it works:**
- Opens a `.txt` file by name, then presents a menu of operations
- All operations read/write the file via `std::fstream`

**Available operations:**
| # | Operation |
|---|-----------|
| 1 | Append text to file |
| 2 | Display file content |
| 3 | Empty the file |
| 4 | Encrypt content (Vigenère cipher) |
| 5 | Decrypt content |
| 6 | Merge another file |
| 7 | Count words |
| 8 | Count characters |
| 9 | Count lines |
| 10 | Search for a word |
| 11 | Count occurrences of a word |
| 12 | Convert to uppercase |
| 13 | Convert to lowercase |
| 14 | Capitalize first letter of each word |

**Compile & Run:**
```bash
g++ text_editor.cpp -o text_editor
./text_editor
```

---

## Task
See `task.pdf` for the original assignment specification.
