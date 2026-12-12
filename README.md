# Source to HTML Converter (C Syntax Highlighter)

A command-line utility written in C that reads `.c` source files, performs lexical tokenization, and generates a styled `.html` document with **color-coded syntax highlighting**.

## 📌 Overview

Code editors and documentation tools use syntax highlighting to make source code easier to read and debug. This project combines a finite-state lexical parser with HTML generation to classify C language constructs—such as keywords, preprocessor directives, comments, strings, constants, and operators—and wrap each token in custom HTML/CSS styling tags.

## ✨ Features

* **Full C Syntax Highlighting:** Color-codes reserved keywords, data types, preprocessor directives (`#include`, `#define`), header files, comments (`//` and `/* ... */`), string literals, character constants, and numbers.
* **HTML Entity Escaping:** Automatically converts special source characters (`<`, `>`, `&`) into valid HTML entities (`&lt;`, `&gt;`, `&amp;`) so code renders safely without breaking HTML tags.
* **Whitespace & Formatting Preservation:** Wraps generated output inside `<pre>` tags to preserve original indentation, spacing, and line breaks.
* **Custom Output Naming:** Generates `<input_file>.html` by default or accepts a custom output filename via command-line arguments.

## 🛠️ Tech Stack & Concepts

* **Language:** C (C99/C11)
* **Output Format:** HTML5 & Inline CSS
* **Compiler:** GCC
* **Core Concepts:** State-Machine Event Parsing, Lexical Analysis, Character Stream Buffering (`fgetc`, `ungetc`), HTML Escaping, File I/O, CLI Argument Parsing.

## 📂 Project Structure

```text
├── src/
│   ├── main.c           # CLI argument validation, file handling, and HTML header/footer setup
│   ├── s2html_event.c   # State machine that detects token boundaries and classifies events
│   ├── s2html_event.h   # Parser event enums, states, and token structure definitions
│   ├── s2html_conv.c    # Maps classified tokens to color-coded HTML <span> tags
│   └── s2html_conv.h    # HTML conversion function prototypes
└── samples/
    ├── test.c           # Sample C source file used as input
    └── test.c.html      # Sample generated HTML output with syntax highlighting
```

## 🚀 Getting Started

### Prerequisites

* GCC compiler installed on Linux, macOS, or Windows (MinGW/WSL).

### Compilation

Compile all `.c` source files into an executable:

```bash
gcc src/*.c -o s2html
```

## 💻 Usage

Convert a C source file into a syntax-highlighted HTML file:

```bash
./s2html <source_file.c> [output_file.html]
```

* **`source_file.c`**: Input C file to convert.
* **`output_file.html`** *(Optional)*: Custom output filename (defaults to `<source_file.c>.html` if omitted).

**Example:**
```bash
./s2html samples/test.c samples/test.c.html
```

Open the generated `.html` file in any web browser to view the formatted, color-coded source code.

## 🧠 How It Works

1. **HTML Boilerplate Initialization:** Opens the destination `.html` file and writes the standard HTML structure along with a `<pre>` block to retain code layout.
2. **Event-Driven Lexical Parsing:** Reads the source `.c` file character by character using a state machine (`get_parser_event()`) to detect transitions between comments, strings, preprocessor lines, keywords, and identifiers.
3. **Entity Sanitization & Styling:** Escapes reserved HTML characters (`<`, `>`, `&`) and wraps each recognized token inside styled `<span style="color:...">` elements before closing the HTML document.
