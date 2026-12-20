const vscode = require("vscode");

const completionProvider = require("./providers/completionProvider");
const hoverProvider = require("./providers/hoverProvider");

function activate(context) {
    const selector = { language: "hurtip" };

    const completion =
        vscode.languages.registerCompletionItemProvider(
            selector,
            completionProvider,
            ".",
            '"'
        );

    const hover =
        vscode.languages.registerHoverProvider(
            selector,
            hoverProvider
        );

    context.subscriptions.push(completion, hover);
}

function deactivate() {}

module.exports = { activate, deactivate };
