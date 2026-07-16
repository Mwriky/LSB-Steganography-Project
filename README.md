# LSB Image Steganography using C

A command-line application developed in **C Programming** that securely hides and retrieves secret text messages inside **24-bit BMP images** using the **Least Significant Bit (LSB) Steganography** technique.

---

## 📌 Project Overview

Steganography is the process of hiding confidential information inside another file without noticeably changing its appearance. This project implements **LSB Image Steganography**, where secret text is embedded into the least significant bits of image pixels and later extracted without affecting image quality.

---

## 🚀 Features

- Encode secret text into BMP images
- Decode hidden text from stego images
- Supports 24-bit BMP image format
- Magic string verification for authentication
- Secret file extension encoding
- Secret file size encoding
- Image capacity validation
- Error handling for invalid inputs
- Command-line interface
- Modular implementation using separate source files

---

## 🛠 Technologies Used

- C Programming
- File Handling
- Bit Manipulation
- BMP Image Processing
- Linux
- GCC Compiler
- Makefile

---

## 📂 Project Structure

```
LSB-Image-Steganography
│
├── main.c
├── encode.c
├── decode.c
├── common.h
├── encode.h
├── decode.h
├── types.h
├── makefile
├── README.md
├── .gitignore
└── screenshots/
```

---

## ⚙️ Build the Project

```bash
make
```

or

```bash
gcc *.c -o stego
```

---

## ▶️ Encoding

```bash
./a.out -e beautiful.bmp secret.txt
```

or

```bash
./a.out -e beautiful.bmp secret.txt output.bmp
```

---

## ▶️ Decoding

```bash
./a.out -d output.bmp
```

or

```bash
./a.out -d output.bmp decoded.txt
```

---

## 💡 Concepts Implemented

- Least Significant Bit (LSB) Algorithm
- Bitwise Operations
- Binary File Processing
- File I/O
- Command-Line Arguments
- BMP Image Structure
- Modular Programming
- Memory Management
- Error Handling

---

## 📸 Project Screenshots

### Project Execution

Encoding Process

![Encoding](screenshots/Screenshot%202026-06-23%20183758.png)

---

Decoding Process

![Decoding](screenshots/Screenshot%202026-06-23%20183816.png)

---

Successful Output

![Output](screenshots/Screenshot%202026-06-23%20183833.png)

---

Program Validation

![Validation](screenshots/Screenshot%202026-06-23%20183854.png)

---

Additional Execution

![Execution](screenshots/Screenshot%202026-06-23%20184013.png)

---

Final Output

![Final](screenshots/Screenshot%202026-06-23%20184159.png)

---

## 🎯 Learning Outcomes

Through this project, I gained practical experience in:

- Advanced C Programming
- File Handling in C
- Bit Manipulation Techniques
- Binary File Processing
- Linux Development Environment
- Makefile Automation
- Debugging and Testing
- Writing Modular and Maintainable Code

---

## 👨‍💻 Author

**Madhan Kumar P**

Aspiring Embedded Systems Engineer

- Embedded C
- Linux
- Microcontrollers
- Firmware Development
