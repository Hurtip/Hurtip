const vscode = require("vscode");
const { keywords, builtins } = require("../data/language");
const { libraries } = require("../data/libraries");
const { getImportedLibraries } = require("../utils/imports");

function createHover(signature, description, category, range) {
    const markdown = new vscode.MarkdownString();

    markdown.appendCodeblock(signature, "hurtip");
    markdown.appendMarkdown("\n\n");
    markdown.appendText(description);
    markdown.appendMarkdown("\n\n---\n\n");
    markdown.appendText(category);

    return new vscode.Hover(markdown, range);
}

function provideHover(document, position) {
    const range = document.getWordRangeAtPosition(
        position,
        /[a-zA-Z_]\w*/
    );

    if (!range) {
        return;
    }

    const word = document.getText(range);
    const line = document.lineAt(position.line).text;

    const before = line.slice(0, range.start.character);

    const source = document.getText(
        new vscode.Range(
            new vscode.Position(0, 0),
            position
        )
    );

    const imports = getImportedLibraries(source);

    const memberMatch = before.match(
        /\b([a-zA-Z_]\w*)\.$/
    );

    if (memberMatch) {
        const alias = memberMatch[1];
        const libraryName = imports.get(alias);

        if (!libraryName) {
            return;
        }

        const library = libraries[libraryName];

        if (!Object.hasOwn(library.functions, word)) {
            return;
        }

        const [parameters, description] =
            library.functions[word];

        return createHover(
            `${alias}.${word}(${parameters})`,
            description,
            `Hurtip native library: ${libraryName}`,
            range
        );
    }

    if (Object.hasOwn(keywords, word)) {
        return createHover(
            word,
            keywords[word],
            "Hurtip keyword",
            range
        );
    }

    if (Object.hasOwn(builtins, word)) {
        return createHover(
            `${word}()`,
            builtins[word],
            "Hurtip built-in function",
            range
        );
    }

    if (imports.has(word)) {
        const libraryName = imports.get(word);
        const library = libraries[libraryName];

        return createHover(
            word,
            library.description,
            `Hurtip native library: ${libraryName}`,
            range
        );
    }

    return;
}

module.exports = { provideHover };
