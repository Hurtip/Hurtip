const libraries = {
    math: {
        description: "Mathematical operations and constants.",
        functions: {
            sum: ["a, b", "Adds two numbers."],
            sub: ["a, b", "Subtracts two numbers."],
            mul: ["a, b", "Multiplies two numbers."],
            div: ["a, b", "Divides two numbers."],
            pow: ["base, exponent", "Raises a number to a power."],
            sin: ["x", "Returns the sine."],
            cos: ["x", "Returns the cosine."],
            tan: ["x", "Returns the tangent."],
            asin: ["x", "Returns the arc sine."],
            acos: ["x", "Returns the arc cosine."],
            atan: ["x", "Returns the arc tangent."],
            abs: ["x", "Returns the absolute value."],
            inv: ["x", "Returns the reciprocal."],
            exp: ["x", "Returns the exponential."],
            log10: ["x", "Returns the base-10 logarithm."],
            log: ["x", "Returns the natural logarithm."],
            log2: ["x", "Returns the base-2 logarithm."],
            sqrt: ["x", "Returns the square root."],
            cbrt: ["x", "Returns the cube root."],
            sinh: ["x", "Returns the hyperbolic sine."],
            cosh: ["x", "Returns the hyperbolic cosine."],
            tanh: ["x", "Returns the hyperbolic tangent."],
            asinh: ["x", "Returns the inverse hyperbolic sine."],
            acosh: ["x", "Returns the inverse hyperbolic cosine."],
            atanh: ["x", "Returns the inverse hyperbolic tangent."],
            atan2: ["y, x", "Returns the two-argument arc tangent."],
            floor: ["x", "Rounds down."],
            ceil: ["x", "Rounds up."],
            mod: ["a, b", "Returns the floating-point remainder."],
            round: ["x", "Rounds to the nearest integer."],
            trunc: ["x", "Removes the fractional part."],
            hypot: ["a, b", "Returns the hypotenuse."],
            logHypot: ["a, b", "Returns the logarithm of the hypotenuse."],
            sign: ["x", "Returns the sign of a number."],
            PI: ["", "Returns the mathematical constant pi."],
            E: ["", "Returns Euler's number."],
            PHI: ["", "Returns the golden ratio."]
        }
    },
    string: {
        description: "String manipulation and conversion.",
        functions: {
            indexOf: ["text, search", "Finds the first occurrence or returns -1."],
            lastIndexOf: ["text, search", "Finds the last occurrence or returns -1."],
            charAt: ["text, index", "Returns the byte at a specified index."],
            slice: ["text, start, end", "Extracts a substring, excluding the end index."],
            reverse: ["text", "Reverses the string bytes."],
            length: ["text", "Returns the string length in bytes."],
            includes: ["text, search", "Checks whether a string contains a value."],
            startsWith: ["text, search", "Checks whether a string starts with a value."],
            isNumeric: ["text", "Checks whether a string represents a number."],
            toNumber: ["text", "Converts a numeric string to a number."]
        }
    }
};

module.exports = { libraries };
