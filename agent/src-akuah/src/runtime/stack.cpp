#include "runtime.hpp"
// 初值由建置工具讀取版面資料後填入。
volatile U32 __attribute__((address_space(1))) stackptr;
