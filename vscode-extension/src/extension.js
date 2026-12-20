const vscode = require("vscode");

const completionProvider = require("./providers/completionProvider");
const hoverProvider = require("./providers/hoverProvider");
const signatureHelpProvider = require("./providers/signatureHelpProvider");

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

    const signatureHelp =
        vscode.languages.registerSignatureHelpProvider(
            selector,
            signatureHelpProvider,
            "(",
            ","
        );

    context.subscriptions.push(
        completion,
        hover,
        signatureHelp
    );
}

function deactivate() {}

module.exports = { activate, deactivate };
