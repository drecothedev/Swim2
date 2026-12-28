#ifdef __EMSCRIPTEN__
#include "runner.h"
#include <emscripten/bind.h>

namespace {
using emscripten::val;

val runSwim(const std::string& source) {
    val result = val::object();
    RunResult data;
    if (source.size() > 65536) {
        data.error = "Playground source exceeds 65536 UTF-8 bytes.";
    } else {
        data = run(source);
    }
    result.set("output", data.output);
    result.set("error", data.error ? val(*data.error) : val::null());
    return result;
}
}

EMSCRIPTEN_BINDINGS(swim) {
    emscripten::function("runSwim", &runSwim);
}
#endif
