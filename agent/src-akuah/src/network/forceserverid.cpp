#include "functions.hpp"

// 原函式 6986
void forceserverid(U32 id) {
    const U32 size = textlength(id);

    // 清空字串，保留已配置的緩衝區。
    auto clear = [](U32 text) {
        if (load<S8>(text, 11) < 0) {
            store<U8>(load<U32>(text, 0), 0, 0);
            store<U32>(text, 4, 0);
        } else {
            store<U8>(text, 11, 0);
            store<U8>(text, 0, 0);
        }
    };
    clear(5440272);
    clear(5440284);
    assigntextbytes(5440260, id, size);
}
