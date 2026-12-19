const keywords = {
    create: "Declare a variable.",
    function: "Declare a function.",
    if: "Execute a conditional block.",
    else: "Execute an alternative conditional block.",
    while: "Repeat a block while a condition is true.",
    for: "Create a loop.",
    return: "Return a value from a function.",
    break: "Exit the current loop.",
    continue: "Continue to the next loop iteration.",
    import: "Import a native library.",
    load: "Load a Hurtip module.",
    as: "Define an alias.",
    and: "Logical AND operator.",
    or: "Logical OR operator.",
    not: "Logical NOT operator.",
    true: "Boolean true value.",
    false: "Boolean false value."
};

const builtins = {
    view: "Display values in the console.",
    read: "Read input from the console.",
    write: "Write values to the console."
};

module.exports = { keywords, builtins };
