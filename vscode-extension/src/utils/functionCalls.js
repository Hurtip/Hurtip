function findActiveCall(source) {
    const stack = [];

    let inString = false;
    let inComment = false;
    let escaped = false;

    for (let i = 0; i < source.length; ++i) {
        const char = source[i];
        const next = source[i + 1];

        if (inComment) {
            if (char === "\n") {
                inComment = false;
            }
            continue;
        }

        if (inString) {
            if (escaped) {
                escaped = false;
            } else if (char === "\\") {
                escaped = true;
            } else if (char === '"') {
                inString = false;
            }
            continue;
        }

        if (char === "/" && next === "/") {
            inComment = true;
            ++i;
            continue;
        }

        if (char === '"') {
            inString = true;
            continue;
        }

        if (char === "(") {
            const before = source.slice(0, i);

            const match = before.match(
                /\b([a-zA-Z_]\w*(?:\.[a-zA-Z_]\w*)?)\s*$/
            );

            stack.push({
                type: "(",
                name: match ? match[1] : null,
                activeParameter: 0,
                offset: i
            });

        } else if (char === "[" || char === "{") {
            stack.push({ type: char });

        } else if (char === ")" || char === "]" || char === "}") {
            const expected = {
                ")": "(",
                "]": "[",
                "}": "{"
            };

            if (stack.at(-1)?.type === expected[char]) {
                stack.pop();
            }

        } else if (char === ",") {
            const current = stack.at(-1);

            if (current?.type === "(") {
                ++current.activeParameter;
            }
        }
    }

    if (inComment || inString) {
        return null;
    }

    for (let i = stack.length - 1; i >= 0; --i) {
        const entry = stack[i];

        if (entry.type === "(" && entry.name) {
            return entry;
        }
    }

    return null;
}

module.exports = { findActiveCall };
