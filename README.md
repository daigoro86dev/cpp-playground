# 📘 C++ Playground CLI (REPL)

A lightweight **C++ developer productivity tool** — run and test snippets in an **interactive REPL** with support for:

- Persistent **variables, functions, and classes** across runs.
- Adding **headers** dynamically (`:addheader vector`).
- Mixing **one-off snippets** with reusable code.
- Clean **CMake-based project structure**.
- Portable via **Docker**.

---

## ✨ Features

- **Interactive REPL**
  - Enter code interactively and execute with `:run`.
  - Keep global state between runs (persistent functions, variables).
- **Dynamic Headers**
  - Add headers during the session (`:addheader cstring`).
- **Persistent Code**
  - Use `:persist` to add functions or globals outside of `main()`.
- **Snippet Buffer**
  - Multi-line snippets are collected until `:run`.
- **Clear Session**
  - Reset the snippet buffer with `:clear`.

---

## 🏗️ Core Implementation

- **OOP Design**  
  - Core logic encapsulated in the `Playground` class (`include/Playground.hpp`, `src/Playground.cpp`).
  - Handles session file generation, compilation, and execution.

- **Session File Workflow**
  1. Generate a temporary file (`snippet.cpp`).
  2. Write:
     - Always-included headers (`<bits/stdc++.h>`).
     - User-added headers.
     - Persistent code (globals, functions).
     - Snippet code inside `main()`.
  3. Compile with `g++` (`C++20`, warnings enabled).
  4. Execute the binary.

- **CMake Build**  
  - Clean separation: `src/` for implementation, `include/` for headers, `build/` for build artifacts.

---

## 📂 Project Structure

```
cpp-playground/
│── CMakeLists.txt
│── include/
│   └── Playground.hpp
│── src/
│   ├── main.cpp
│   └── Playground.cpp
│── build/          # created by CMake
│── Dockerfile
│── README.md
```

---

## ⚙️ Setup & Execution

### 🔧 Local Build

```bash
# Clone repository
git clone https://github.com/daigoro86dev/cpp-playground.git
cd cpp-playground

# Build
mkdir build && cd build
cmake ..
make

# Run REPL
./cpp-playground
```

---

### 🐳 Run with Docker

#### Build Image

```bash
docker build -t cpp-playground .
```

#### Run Container

```bash
docker run --rm -it cpp-playground
```

---

## 🖥️ Example REPL Session

```
=== C++ Playground REPL (Persistent) ===
Commands:
  :run          → Compile & run current snippet
  :persist      → Add persistent code (outside main)
  :addheader H  → Add header (e.g. vector)
  :clear        → Clear current snippet buffer
  :exit         → Quit

cpp> :addheader cstring
[Added header <cstring>]

cpp> :persist
Enter persistent code (end with a single "."):
char buffer[50];
.
cpp> strcpy(buffer, "hello world");
cpp> cout << "Length: " << strlen(buffer) << endl;
cpp> :run
Length: 11
```

---


## 📜 License

[MIT](./LICENSE) © 2025 Bruno Maio