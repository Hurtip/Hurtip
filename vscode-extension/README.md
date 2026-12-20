# Hurtip

**English** |
[Português (Brasil)](https://github.com/Hurtip/Hurtip/blob/main/vscode-extension/README.pt-BR.md)

![Hurtip](icons/hurtip-file.png)

Official Visual Studio Code extension for Hurtip, an independent, experimental
and open-source programming language.

![Version](https://img.shields.io/badge/version-0.3.0-38BDF8)
![License](https://img.shields.io/badge/license-MIT-38BDF8)
![Status](https://img.shields.io/badge/status-experimental-38BDF8)
![Open Source](https://img.shields.io/badge/open-source-38BDF8)

## About Hurtip

Hurtip is an independent programming language developed in C++17.

The project explores simplicity, experimentation and accessibility, encouraging
people to learn programming, develop their own projects and contribute to
open-source development.

## Extension Features

- Syntax highlighting for `.hurtip` files.
- Variable and function declaration highlighting.
- Conditional statements and loops.
- Arithmetic, comparison and logical operators.
- Arrays and module imports.
- Boolean values and scientific notation.
- Highlighting for `view()`, `read()` and `write()`.
- Automatic closing of brackets, parentheses and quotes.
- Line comment support.
- Official Hurtip file icons.
- Seti + Hurtip file icon theme.

## Hurtip Origin

Hurtip Origin is the official dark color theme for Hurtip, designed to
provide a distinctive visual identity and improve code readability.

- Custom syntax highlighting.
- Green numeric constants (`#64FF9A`).
- Lime highlighting for `++` and `--` sequences (`#CCFF33`).
- Customized editor and terminal colors.

To enable Hurtip Origin:

1. Open the Command Palette.
2. Search for `Preferences: Color Theme`.
3. Select `Hurtip Origin`.

## IntelliSense

The extension provides code completion, contextual documentation and
function parameter assistance for Hurtip developers.

- Autocomplete for 17 language keywords.
- Autocomplete for the built-in functions `view()`, `read()` and `write()`.
- Native library import suggestions.
- Contextual completion for 47 native library functions.
- Library alias recognition.
- Function signatures and descriptions in completion suggestions.
- Editable function argument placeholders.
- Automatic indentation.

### Native Library Completion

Import a native library and type its name followed by a dot to explore
the available functions.

```hurtip
import "math"

create result = math.sqrt(16)
view(result)
```

Library aliases are also supported:

```hurtip
import "math" as m

view(m.sum(10, 20))
```

Press `Ctrl + Space` to manually trigger completion suggestions.

The current library catalog includes 37 mathematical functions and
10 string functions.

### Hover Documentation

Hover over supported keywords, built-in functions and native library
functions to display contextual documentation.

- Documentation for 17 language keywords.
- Documentation for 3 built-in functions.
- Documentation for 47 native library functions.
- Function signatures and descriptions.
- Library alias recognition.

```hurtip
import "math" as m

create result = m.pow(2, 8)
view(result)
```

Hover over `pow` to display its documentation.

### Signature Help

Displays function signatures and highlights the active parameter
while writing function arguments.

- Automatic activation when typing parentheses and commas.
- Active parameter highlighting.
- Nested function call recognition.
- Library alias support.
- Handling of commas inside strings and arrays.

Press `Ctrl + Shift + Space` to manually trigger parameter hints.

### User-defined Symbol Completion

The extension recognizes variable and function declarations
preceding the cursor.

```hurtip
create frequency = 440
create amplitude = 0.15

function calculateWave(frequency, amplitude)
{
    return frequency * amplitude
}

view(calculateWave(frequency, amplitude))
```

Typing `fre` suggests `frequency`.

Typing `cal` suggests `calculateWave` with editable argument
placeholders.

Use `Tab` to navigate between arguments.

### Current IntelliSense Limitations

- Text-based symbol recognition.
- No complete semantic scope analysis.
- Local function parameters are not independently suggested.
- Declarations following the cursor are not suggested.
- Possible duplicate suggestions in shadowing scenarios.
- Hover and Signature Help for user-defined functions are not yet available.
- Simplified built-in function signatures.

## Code Snippets

Hurtip provides 14 official snippets to simplify common programming tasks.

| Prefix | Description |
| --- | --- |
| `create` | Variable declaration |
| `function` | Function declaration |
| `if` | Conditional statement |
| `ifelse` | If-else statement |
| `else` | Alternative conditional block |
| `while` | While loop |
| `for` | For loop |
| `view` | Display values |
| `read` | Read console input |
| `write` | Write console output |
| `import` | Import a native library |
| `importas` | Import a library with an alias |
| `load` | Load a module |
| `loadas` | Load a module with an alias |

Type a snippet prefix, press `Ctrl + Space` and select the suggestion.

Use `Tab` to navigate between editable placeholders.

## Changelog

- [English](https://github.com/Hurtip/Hurtip/blob/main/vscode-extension/CHANGELOG.md)
- [Brazilian Portuguese](https://github.com/Hurtip/Hurtip/blob/main/vscode-extension/CHANGELOG.pt-BR.md)

## Your First Program

```hurtip
create name = read("What is your name? ")

view("Hello, " + name)
view("Welcome to Hurtip!")
```

## Getting Started

1. Install the Hurtip extension.
2. Download the Hurtip interpreter.
3. Create a file with the `.hurtip` extension.
4. Start writing your first program.

The interpreter is available for Windows and Linux (x64).

[Download Hurtip](https://github.com/Hurtip/Hurtip/releases)

The extension provides editor support. It does not include the interpreter or
execute Hurtip programs by itself.

## File Icon Theme

To enable Seti + Hurtip:

1. Open the Command Palette.
2. Search for `Preferences: File Icon Theme`.
3. Select `Seti + Hurtip`.

## Learn with Hurtip

Never written a line of code?

Hurtip Learning is a free educational platform designed to help beginners
explore programming through practical exercises, programming logic and
open-source collaboration.

Learn at your own pace, experiment with code and use artificial intelligence as
a learning tool.

The learning material is currently available in Brazilian Portuguese.

[Explore Hurtip Learning](https://hurtip.github.io/learning/)

## More Than a Programming Language

Hurtip is an independent initiative exploring technology, education and
open-source development.

Our goal is to build an underground movement where curious minds, self-taught
programmers, beginners and experienced developers can experiment, share
knowledge and build something together.

You do not need previous programming experience to become part of this
community.

## Project Status

Hurtip remains under experimental development.

This extension targets the syntax available in Hurtip v0.1.0-alpha.3.

Language features, syntax and behavior may evolve as the project progresses.

## Contributing

Contributions, experiments, feedback and constructive criticism are welcome.

You can contribute by:

- Developing programs and libraries.
- Reporting bugs and unexpected behavior.
- Improving documentation.
- Suggesting new language features.
- Contributing to the interpreter or editor extension.
- Sharing your knowledge with the community.

## Useful Links

- [Official Repository](https://github.com/Hurtip/Hurtip)
- [Downloads](https://github.com/Hurtip/Hurtip/releases)
- [Hurtip Learning](https://hurtip.github.io/learning/)
- [Community Discussions](https://github.com/Hurtip/Hurtip/discussions)
- [Report an Issue](https://github.com/Hurtip/Hurtip/issues)
- [Support the Project](https://github.com/sponsors/joao01020)

## Third-party Acknowledgements

The Seti + Hurtip file icon theme is based on:

- [Seti UI](https://github.com/jesseweed/seti-ui) by Jesse Weed.
- [Visual Studio Code](https://github.com/microsoft/vscode) by Microsoft.

The original license and copyright notices are included in the extension
package.

## License

The Hurtip extension is distributed under the MIT License.

Third-party components are subject to their respective licenses.

---

**Independent. Experimental. Open source.**

**Learn. Experiment. Create. Contribute.**
