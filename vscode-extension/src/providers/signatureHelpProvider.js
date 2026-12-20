const vscode = require("vscode");

const { builtins } = require("../data/language");
const { libraries } = require("../data/libraries");
const { builtinSignatures } = require("../data/signatures");

const { getImportedLibraries } = require("../utils/imports");
const { findActiveCall } = require("../utils/functionCalls");

function resolveSignature(name, imports) {
    if (name.includes(".")) {
        const [alias, member] = name.split(".");
        const libraryName = imports.get(alias);

        if (!libraryName) {
            return null;
        }

        const library = libraries[libraryName];

        if (!Object.hasOwn(library.functions, member)) {
            return null;
        }

        const [parameters, description] =
            library.functions[member];

        return {
            parameters: parameters
                ? parameters.split(",").map(p => p.trim())
                : [],
            description,
            variadic: false
        };
    }

    if (!Object.hasOwn(builtinSignatures, name)) {
        return null;
    }

    return {
        ...builtinSignatures[name],
        description: builtins[name]
    };
}

function provideSignatureHelp(document, position) {
    const source = document.getText(
        new vscode.Range(
            new vscode.Position(0, 0),
            position
        )
    );

    const call = findActiveCall(source);

    if (!call) {
        return;
    }

    const imports = getImportedLibraries(
        source.slice(0, call.offset)
    );

    const metadata = resolveSignature(
        call.name,
        imports
    );

    if (!metadata) {
        return;
    }

    const label =
        `${call.name}(${metadata.parameters.join(", ")})`;

    const signature = new vscode.SignatureInformation(
        label,
        new vscode.MarkdownString(metadata.description)
    );

    signature.parameters = metadata.parameters.map(
        parameter => new vscode.ParameterInformation(parameter)
    );

    const help = new vscode.SignatureHelp();

    help.signatures = [signature];
    help.activeSignature = 0;

    help.activeParameter = Math.max(
        0,
        Math.min(
            call.activeParameter,
            metadata.parameters.length - 1
        )
    );

    return help;
}

module.exports = { provideSignatureHelp };
