#pragma once

namespace florr::core {

template <typename... Functions>
struct Overload : Functions... {
  using Functions::operator()...;
};

}  // namespace florr::core
