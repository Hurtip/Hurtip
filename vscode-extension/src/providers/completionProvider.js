const vscode = require("vscode");
const { keywords, builtins } = require("../data/language");
const { libraries } = require("../data/libraries");

const { getImportedLibraries } = require("../utils/imports");
const { getDocumentSymbols } = require("../utils/symbols");

function provideCompletionItems(document, position) {
    const line = document.lineAt(position.line).text;
    const prefix = line.slice(0, position.character);

    const importMatch = prefix.match(/^\s*import\s+"([^"]*)$/);

    if (importMatch) {
        return Object.entries(libraries).map(([name, library]) => {
            const item = new vscode.CompletionItem(
                name,
                vscode.CompletionItemKind.Module
            );

            item.detail = "Hurtip native library";
            item.documentation = new vscode.MarkdownString(
                library.description
            );

            const start = position.translate(0, -importMatch[1].length);
            const suffix = line.slice(position.character).match(/^\w*/)[0];

            item.range = new vscode.Range(
                start,
                position.translate(0, suffix.length)
            );

            return item;
        });
    }

    if (/^\s*import\b/.test(prefix)) {
        return [];
    }

    const memberMatch = prefix.match(
        /\b([a-zA-Z_]\w*)\.([a-zA-Z_]\w*)?$/
    );

    const source = document.getText(
        new vscode.Range(new vscode.Position(0, 0), position)
    );

    const imports = getImportedLibraries(source);

    if (memberMatch) {
        const alias = memberMatch[1];
        const libraryName = imports.get(alias);

        if (!libraryName) {
            return [];
        }

        const library = libraries[libraryName];

        return Object.entries(library.functions).map(
            ([name, [parameters, description]]) => {
                const item = new vscode.CompletionItem(
                    name,
                    vscode.CompletionItemKind.Function
                );

                item.detail = `${alias}.${name}(${parameters})`;
                item.documentation = new vscode.MarkdownString(
                    description
                );

                const snippet = new vscode.SnippetString();

                snippet.appendText(`${name}(`);

                if (parameters) {
                    parameters.split(", ").forEach((parameter, index) => {
                        if (index > 0) {
                            snippet.appendText(", ");
                        }

                        snippet.appendPlaceholder(parameter, index + 1);
                    });
                }

                snippet.appendText(")");
                snippet.appendTabstop(0);

                item.insertText = snippet;

                return item;
            }
        );
    }

    const items = [];

    for (const [name, description] of Object.entries(keywords)) {
        const item = new vscode.CompletionItem(
            name,
            vscode.CompletionItemKind.Keyword
        );

        item.detail = "Hurtip keyword";
        item.documentation = new vscode.MarkdownString(description);
        items.push(item);
    }

    for (const [name, description] of Object.entries(builtins)) {
        const item = new vscode.CompletionItem(
            name,
            vscode.CompletionItemKind.Function
        );

        item.detail = "Hurtip built-in function";
        item.documentation = new vscode.MarkdownString(description);
        items.push(item);
    }

    for (const [alias, libraryName] of imports) {
        const item = new vscode.CompletionItem(
            alias,
            vscode.CompletionItemKind.Module
        );

        item.detail = `Hurtip library: ${libraryName}`;
        items.push(item);
    }


    const symbols = getDocumentSymbols(source);

    for (const symbol of symbols) {
        if (symbol.kind === "variable") {
            const item = new vscode.CompletionItem(
                symbol.name,
                vscode.CompletionItemKind.Variable
            );

            item.detail = "Hurtip variable";
            item.sortText = `0_${symbol.name}`;

            items.push(item);
        }

        else if (symbol.kind === "function") {
            const item = new vscode.CompletionItem(
                symbol.name,
                vscode.CompletionItemKind.Function
            );

            item.detail =
                `${symbol.name}(${symbol.parameters.join(", ")})`;

            item.documentation = new vscode.MarkdownString(
                "User-defined Hurtip function."
            );

            const snippet = new vscode.SnippetString();

            snippet.appendText(`${symbol.name}(`);

            symbol.parameters.forEach((parameter, index) => {
                if (index > 0) {
                    snippet.appendText(", ");
                }

                snippet.appendPlaceholder(parameter, index + 1);
            });

            snippet.appendText(")");
            snippet.appendTabstop(0);

            item.insertText = snippet;
            item.sortText = `0_${symbol.name}`;

            items.push(item);
        }
    }

    return items;
}

module.exports = { provideCompletionItems };
