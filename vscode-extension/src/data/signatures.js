const builtinSignatures = {
    view: {
        parameters: ["...values"],
        variadic: true
    },
    write: {
        parameters: ["...values"],
        variadic: true
    },
    read: {
        parameters: ["prompt"],
        variadic: false
    }
};

module.exports = { builtinSignatures };
