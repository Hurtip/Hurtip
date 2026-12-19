const vscode = require("vscode");
const completionProvider = require("./providers/completionProvider");

function activate(context) {
    const provider = vscode.languages.registerCompletionItemProvider(
        { language: "hurtip" },
        completionProvider,
        ".",
        '"'
    );

    context.subscriptions.push(provider);
}

function deactivate() {}

module.exports = { activate, deactivate };
