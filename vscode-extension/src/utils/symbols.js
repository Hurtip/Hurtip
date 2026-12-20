function getDocumentSymbols(source) {
    const symbols = new Map();

    const cleanSource = source.replace(
        /"(?:\\.|[^"\\])*"|\/\/[^\n]*/g,
        match => match.replace(/[^\n]/g, " ")
    );

    const variablePattern =
        /\bcreate\s+([a-zA-Z_]\w*)/g;

    const functionPattern =
        /\bfunction\s+([a-zA-Z_]\w*)\s*\(([^)]*)\)/g;

    for (const match of cleanSource.matchAll(variablePattern)) {
        const name = match[1];

        symbols.set(name, {
            name,
            kind: "variable"
        });
    }

    for (const match of cleanSource.matchAll(functionPattern)) {
        const name = match[1];

        const parameters = match[2]
            .split(",")
            .map(parameter => parameter.trim())
            .filter(Boolean);

        symbols.set(name, {
            name,
            kind: "function",
            parameters
        });
    }

    return [...symbols.values()];
}

module.exports = { getDocumentSymbols };
