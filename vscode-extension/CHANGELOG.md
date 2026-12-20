# Changelog

[Português brasileiro](CHANGELOG.pt-BR.md)

All notable changes to the Hurtip Visual Studio Code extension will be
documented in this file.

## [Unreleased]

### Added

- Hurtip Origin, the official dark color theme.
- Custom numeric highlighting (`#64FF9A`).
- Custom highlighting for `++` and `--` (`#CCFF33`).
- 14 official code snippets.
- Editable placeholders with Tab navigation.
- Linked loop variable placeholders.
- Autocomplete for 17 language keywords.
- Autocomplete for 3 built-in functions.
- Contextual autocomplete for the `math` and `string` libraries.
- Completion support for 47 native library functions.
- Library alias recognition.
- Function signatures and descriptions in suggestions.
- Editable function argument placeholders.
- Automatic indentation rules.

### Changed

- Introduced a modular JavaScript architecture.
- Centralized language and library metadata.
- Improved contextual syntax highlighting.

### Fixed

- Line comment configuration.
- Snippet registration and loading.
- Completion provider behavior after library imports.
- Redundant activation event declarations.

### Hover Documentation

- Contextual documentation for 17 language keywords.
- Documentation for the built-in functions `view()`, `read()` and `write()`.
- Documentation for 47 native functions from the `math` and `string`
  libraries.
- Display of native function signatures and descriptions.
- Documentation for recognized imported library namespaces.
- Support for imported library aliases.
- Syntax-highlighted function signatures in hover tooltips.
- Reuse of existing completion metadata.

### Signature Help

- Function signature assistance during function calls.
- Active parameter highlighting.
- Automatic activation when typing opening parentheses and commas.
- Support for native functions without parameters.
- Support for variadic built-in functions.
- Recognition of nested function calls.
- Handling of commas inside strings and arrays.
- Recognition of escaped characters inside strings.
- Support for imported library aliases.
- Manual activation using `Ctrl + Shift + Space`.

### User-defined Symbol Completion

- Recognition of variables declared with `create`.
- Recognition of functions declared with `function`.
- Extraction of user-defined function parameter names.
- Automatic function argument insertion.
- Editable argument placeholders.
- Parameter navigation using the Tab key.
- Prioritized completion for user-defined symbols.
- Recognition of declarations preceding the cursor.
- Exclusion of declarations found inside comments and closed strings.
- Integration with the existing native library completion provider.

### Architecture

- Introduced `src/providers/hoverProvider.js`.
- Introduced `src/providers/signatureHelpProvider.js`.
- Introduced `src/utils/symbols.js` for symbol recognition.
- Introduced `src/utils/functionCalls.js` for function call analysis.
- Centralized import resolution in `src/utils/imports.js`.
- Introduced built-in signature metadata in `src/data/signatures.js`.
- Shared language and library metadata across editor providers.
- Registered Hover and Signature Help through the native VS Code API.
- Preserved the existing completion provider architecture.
- No additional external runtime dependencies.
- No changes to the Hurtip interpreter.

### Testing and Validation

- Passed 13 automated function call recognition checks.
- Validated active parameter detection.
- Validated nested function call recognition.
- Validated handling of strings and arrays in function arguments.
- Validated user-defined variable and function recognition.
- Validated function parameter extraction.
- Validated exclusion of declarations inside comments and closed strings.
- Validated JavaScript syntax using `node --check`.
- Validated changes using `git diff --check`.
- Manual Hover and autocomplete testing in Visual Studio Code.
- Local VSIX packaging and installation.

### Known Limitations

- Symbol recognition is based on textual analysis.
- Complete semantic scope analysis is not yet available.
- Local function parameters are not independently suggested.
- Declarations following the cursor are not included in symbol completion.
- Duplicate suggestions may occur in shadowing scenarios.
- Hover documentation may appear inside comments or strings.
- Built-in function signatures use simplified metadata.
- Hover and Signature Help for user-defined functions are not yet available.
- Automated checks are not yet maintained as a permanent test suite.
- The extension does not perform runtime argument or type validation.

## [0.3.0]

### Added

- Syntax highlighting for the `read()` and `write()` functions.
- Support for scientific notation highlighting.
- Brazilian Portuguese extension documentation.
- Hurtip Learning documentation links.
- GitHub Sponsors integration.
- Third-party license files and copyright notices.

### Changed

- Updated syntax highlighting for Hurtip v0.1.0-alpha.3.
- Improved variable and function declaration highlighting.
- Improved highlighting for conditional statements and loops.
- Improved arithmetic, comparison and logical operator highlighting.
- Improved module import and alias highlighting.
- Improved array and property highlighting.
- Improved boolean value highlighting.
- Updated language configuration.
- Improved automatic closing of brackets, braces and quotes.
- Updated official repository and documentation links.
- Updated extension metadata and Marketplace presentation.
- Improved extension documentation and packaging.

## [0.2.0]

### Added

- Official Hurtip visual identity.
- Visual Studio Code Marketplace extension icon.
- Extension discovery keywords.

### Changed

- Updated Hurtip source file icons.
- Updated Seti + Hurtip icon theme.
- Improved extension packaging.
- Improved Marketplace presentation.

## [0.1.0]

### Added

- Initial Hurtip language support.
- Syntax highlighting for `.hurtip` files.
- Language configuration.
- Seti + Hurtip file icon theme.
