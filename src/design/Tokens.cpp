#include "Tokens.h"

namespace valoric::design {

const Tokens& getTokens() {
    static Tokens t{};
    return t;
}

} // namespace valoric::design
