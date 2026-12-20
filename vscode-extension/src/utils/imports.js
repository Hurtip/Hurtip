const { libraries } = require("../data/libraries");

function getImportedLibraries(text) {
    const imports = new Map();

    const pattern =
        /^\s*import\s+"([^"]+)"(?:\s+as\s+([a-zA-Z_]\w*))?/gm;

    for (const match of text.matchAll(pattern)) {
        const library = match[1];
        const alias = match[2] || library;

        if (Object.hasOwn(libraries, library)) {
            imports.set(alias, library);
        }
    }

    return imports;
}

module.exports = { getImportedLibraries };
