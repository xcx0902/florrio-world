#!/usr/bin/env bash
# build-for-termux.sh — 在 Termux (Android) 上构建 florrio-world
#
# 用法:
#   bash build-for-termux.sh [选项]
#
# 选项:
#   --debug        使用 Debug 配置（默认 Release）
#   --dry-run      只打印命令，不实际执行（symlink 实测与并发锁都会跳过）
#   --jobs N       并行编译任务数（默认 2）
#   --retries N    构建失败自动重试次数（默认 2）
#   --continue     由外部 bootstrap 调用时使用
#   -h, --help     显示此帮助
#
# 环境变量:
#   FLORRIO_REPO_URL         覆盖默认仓库地址（仅限 http/https/git/ssh/git@ scp 形式或本地路径）
#   FLORRIO_BUILD_RETRIES    覆盖默认重试次数
#   JOBS                     覆盖默认并行度
#   FLORRIO_BOOTSTRAP_SCRIPT 外部引导脚本路径（由 bootstrap 设置）
#   FLORRIO_SELF_UPDATED     内部使用，防止自更新循环
#   FLORRIO_BUILD_LOCK_HELD  内部使用，标记当前进程已持有并发锁
#   FLORRIO_ALLOW_NON_TERMUX 设为 1 允许在非 Termux 环境运行（仅测试用）
#
# 安全说明:
#   - 本脚本会自动 git pull --ff-only 并在脚本自身更新时 exec 新版。
#     这相当于信任远程仓库最新提交。只应在信任的仓库上运行。
#   - FLORRIO_REPO_URL 和实际 pull 的 remote URL 都会经过协议白名单校验。
#   - git 全局/系统配置（url.*.insteadOf、protocol.*.allow 等）视为本机信任边界。
#   - npm ci 会写入 node_modules 并可能执行 package.json 的 install scripts。
#     这是信任仓库边界的正常行为。
#   - FLORRIO_REPO_URL 只接受受支持协议；ext::/file:: 等会被拒绝。
#   - git clone 使用 -- 防止选项注入。
#   - 并发保护：通过 .git/florrio-termux-build.lock 上的 flock 阻止同一仓库
#     多个实例同时 pull/npm ci/cmake，避免破坏 node_modules 或构建目录。

set -euo pipefail

DEBUG=0
DRY_RUN=0
CONTINUE=0
JOBS="${JOBS:-2}"
RETRIES="${FLORRIO_BUILD_RETRIES:-2}"
DEFAULT_REPO_URL="https://github.com/xcx0902/florrio-world.git"
REPO_URL="${FLORRIO_REPO_URL:-$DEFAULT_REPO_URL}"
REPO_NAME="florrio-world"
BOOTSTRAP_SCRIPT="${FLORRIO_BOOTSTRAP_SCRIPT:-}"

ORIGINAL_ARGS=("$@")

SCRIPT_PATH="${BASH_SOURCE[0]}"
SCRIPT_DIR="$(cd "$(dirname "$SCRIPT_PATH")" && pwd)"
SCRIPT_ABS="$SCRIPT_DIR/$(basename "$SCRIPT_PATH")"

usage() {
  cat <<'USAGE'
用法: bash build-for-termux.sh [选项]

选项:
  --debug        使用 Debug 配置（默认 Release）
  --dry-run      只打印命令，不实际执行
  --jobs N       并行编译任务数（默认 2）
  --retries N    构建失败自动重试次数（默认 2）
  --continue     由外部 bootstrap 调用时使用
  -h, --help     显示此帮助

环境变量:
  FLORRIO_REPO_URL         覆盖默认仓库地址
  FLORRIO_BUILD_RETRIES    覆盖默认重试次数
  JOBS                     覆盖默认并行度
  FLORRIO_ALLOW_NON_TERMUX 设为 1 允许在非 Termux 环境运行（仅测试用）
USAGE
}

while [ $# -gt 0 ]; do
  case "$1" in
    --debug) DEBUG=1; shift ;;
    --dry-run) DRY_RUN=1; shift ;;
    --continue) CONTINUE=1; shift ;;
    --jobs)
      [ $# -ge 2 ] || { echo "--jobs 需要参数" >&2; exit 1; }
      JOBS="$2"; shift 2 ;;
    --jobs=*) JOBS="${1#*=}"; shift ;;
    --retries)
      [ $# -ge 2 ] || { echo "--retries 需要参数" >&2; exit 1; }
      RETRIES="$2"; shift 2 ;;
    --retries=*) RETRIES="${1#*=}"; shift ;;
    -h|--help) usage; exit 0 ;;
    *) echo "未知参数: $1" >&2; usage >&2; exit 1 ;;
  esac
done

case "$JOBS" in
  ''|*[!0-9]*) echo "JOBS 必须是正整数: $JOBS" >&2; exit 1 ;;
esac
[ "$JOBS" -ge 1 ] || { echo "JOBS 必须 >= 1: $JOBS" >&2; exit 1; }

case "$RETRIES" in
  ''|*[!0-9]*) echo "RETRIES 必须是非负整数: $RETRIES" >&2; exit 1 ;;
esac

log() { printf '[build-for-termux] %s\n' "$*"; }
warn() { printf '[build-for-termux] 警告: %s\n' "$*" >&2; }
die() { printf '[build-for-termux] 错误: %s\n' "$*" >&2; exit 1; }

validate_repo_url() {
  case "$1" in
    -*) die "非法仓库 URL: $1" ;;
    https://*|http://*|git://*|ssh://*|git@*|/*|./*|../*) ;;
    *) die "不支持的仓库 URL 协议: $1" ;;
  esac
}

validate_repo_url "$REPO_URL"

if [ "${FLORRIO_ALLOW_NON_TERMUX:-0}" != "1" ]; then
  if [ -z "${PREFIX:-}" ] || [ ! -d "${PREFIX:-}" ]; then
    die "此脚本仅用于 Termux (Android)。设置 FLORRIO_ALLOW_NON_TERMUX=1 可覆盖。"
  fi
fi

if [ "$REPO_URL" != "$DEFAULT_REPO_URL" ]; then
  warn "使用非官方仓库 URL: $REPO_URL（将自动拉取并执行其代码）"
fi

run() {
  if [ "$DRY_RUN" = 1 ]; then
    printf '[dry-run]'
    printf ' %q' "$@"
    printf '\n'
  else
    "$@"
  fi
}

acquire_build_lock() {
  [ "$DRY_RUN" = 1 ] && return 0
  [ "${FLORRIO_BUILD_LOCK_HELD:-0}" = "1" ] && return 0
  command -v flock >/dev/null 2>&1 || die "缺少 flock（pkg install util-linux），无法防止并发构建"
  local lock="$REPO_ROOT/.git/florrio-termux-build.lock"
  exec {FLORRIO_LOCK_FD}>"$lock" || die "无法创建构建锁: $lock"
  if ! flock -n "$FLORRIO_LOCK_FD"; then
    die "另一个 build-for-termux.sh 进程正在运行（锁: $lock）。等待其结束后重试。"
  fi
  export FLORRIO_BUILD_LOCK_HELD=1
  log "已获取构建锁: $lock"
}

hash_file() {
  local file="$1"
  [ -f "$file" ] || { printf 'missing'; return 0; }
  if command -v sha256sum >/dev/null 2>&1; then
    sha256sum "$file" | cut -d' ' -f1
  elif command -v sha1sum >/dev/null 2>&1; then
    sha1sum "$file" | cut -d' ' -f1
  else
    die "缺少 sha256sum/sha1sum，无法计算文件 hash"
  fi
}

symlink_supported() {
  local dir="$1"
  local tmp
  tmp="$(mktemp -d "${dir%/}/.florrio-symlink-test.XXXXXX" 2>/dev/null || true)"
  [ -n "$tmp" ] || return 1
  local ok=0
  if ln -s -- "$tmp" "$tmp/link" 2>/dev/null; then
    ok=1
  fi
  rm -rf -- "$tmp"
  [ "$ok" = 1 ]
}

check_symlink_dir() {
  local dir="$1"
  case "$dir" in
    /storage/*|/sdcard/*)
      die "目录 '$dir' 位于 Android 共享存储，不支持符号链接。请移动到 Termux 私有目录（如 ~）后重试。" ;;
  esac
  if [ "$DRY_RUN" = 1 ]; then
    return 0
  fi
  if symlink_supported "$dir"; then
    return 0
  fi
  die "目录 '$dir' 所在文件系统不支持符号链接。请移动到支持 symlink 的位置（如 ~）后重试。"
}

install_missing_tools() {
  local missing=()
  command -v git >/dev/null 2>&1 || missing+=(git)
  command -v cmake >/dev/null 2>&1 || missing+=(cmake)
  command -v ninja >/dev/null 2>&1 || missing+=(ninja)
  if ! command -v clang++ >/dev/null 2>&1 && ! command -v c++ >/dev/null 2>&1; then
    missing+=(clang)
  fi
  command -v node >/dev/null 2>&1 || missing+=(nodejs-lts)
  command -v python3 >/dev/null 2>&1 || missing+=(python)
  command -v pkg-config >/dev/null 2>&1 || missing+=(pkg-config)
  command -v flock >/dev/null 2>&1 || missing+=(util-linux)

  if [ ${#missing[@]} -gt 0 ]; then
    log "缺少: ${missing[*]}"
    if [ -z "${PREFIX:-}" ] || ! command -v pkg >/dev/null 2>&1; then
      die "非 Termux 环境，无法自动安装: ${missing[*]}"
    fi
    run pkg install -y "${missing[@]}" || die "pkg install 失败"
    if [ "$DRY_RUN" != 1 ]; then
      hash -r 2>/dev/null || true
    fi
  fi

  local lib_missing=()
  local libdir="${PREFIX:-/usr}/lib"
  if command -v pkg-config >/dev/null 2>&1 && pkg-config --exists sqlite3 2>/dev/null; then
    :
  elif [ -f "$libdir/libsqlite3.so" ]; then
    :
  else
    lib_missing+=(sqlite)
  fi
  if command -v pkg-config >/dev/null 2>&1 && pkg-config --exists openssl 2>/dev/null; then
    :
  elif [ -f "$libdir/libcrypto.so" ]; then
    :
  else
    lib_missing+=(openssl)
  fi

  if [ ${#lib_missing[@]} -gt 0 ]; then
    log "缺少库: ${lib_missing[*]}"
    if [ -z "${PREFIX:-}" ] || ! command -v pkg >/dev/null 2>&1; then
      die "非 Termux 环境，无法自动安装: ${lib_missing[*]}"
    fi
    run pkg install -y "${lib_missing[@]}" || die "pkg install 失败"
    if [ "$DRY_RUN" != 1 ]; then
      hash -r 2>/dev/null || true
    fi
  fi

  log "构建依赖已满足"
}

find_repo_root() {
  local dir="$1"
  command -v git >/dev/null 2>&1 || return 1
  local top
  top="$(git -C "$dir" rev-parse --show-toplevel 2>/dev/null || true)"
  [ -n "$top" ] || return 1
  if [ "$(basename "$top")" = "$REPO_NAME" ]; then
    printf '%s' "$top"
    return 0
  fi
  return 1
}

verify_build_paths() {
  local repo_root="$1" build_dir="$2"
  local repo_real
  repo_real="$(realpath -m -- "$repo_root" 2>/dev/null || true)"
  [ -n "$repo_real" ] || die "无法解析仓库路径: $repo_root"

  local p pr
  for p in build build/world build/world/native node_modules; do
    if [ -L "$repo_root/$p" ]; then
      die "构建路径含符号链接，拒绝继续: $p"
    fi
    pr="$(realpath -m -- "$repo_root/$p" 2>/dev/null || true)"
    if [ "${pr#"$repo_real"/}" = "$pr" ]; then
      die "构建路径逃逸仓库: $p -> $pr"
    fi
  done

  local bd_real
  bd_real="$(realpath -m -- "$repo_root/$build_dir" 2>/dev/null || true)"
  if [ -z "$bd_real" ]; then
    die "无法解析构建目录路径: $build_dir"
  fi
  if [ "${bd_real#"$repo_real"/}" = "$bd_real" ]; then
    die "构建目录逃逸仓库: $build_dir -> $bd_real"
  fi
}

cleanup_bootstrap() {
  [ "$CONTINUE" = 1 ] || return 0
  [ -n "$BOOTSTRAP_SCRIPT" ] || return 0
  [ ! -L "$BOOTSTRAP_SCRIPT" ] || return 0

  local target_real repo_real self_real
  target_real="$(realpath -m -- "$BOOTSTRAP_SCRIPT" 2>/dev/null || true)"
  repo_real="$(realpath -m -- "$REPO_ROOT" 2>/dev/null || true)"
  self_real="$(realpath -m -- "$SCRIPT_ABS" 2>/dev/null || true)"
  [ -n "$target_real" ] && [ -n "$repo_real" ] || return 0

  if [ "${target_real#"$repo_real"/}" != "$target_real" ]; then
    log "跳过删除仓库内脚本: $target_real"
    return 0
  fi
  [ "$(basename -- "$target_real")" = "build-for-termux.sh" ] || return 0
  [ "$target_real" != "$self_real" ] || return 0
  [ -f "$target_real" ] || return 0
  [ ! -L "$target_real" ] || return 0

  run rm -f -- "$target_real"
}

pull_with_self_update() {
  local branch pull_remote pull_url
  branch="$(git rev-parse --abbrev-ref HEAD 2>/dev/null || true)"
  if [ -n "$branch" ] && [ "$branch" != "HEAD" ]; then
    pull_remote="$(git config --get "branch.$branch.remote" 2>/dev/null || true)"
  fi
  if [ -z "${pull_remote:-}" ]; then
    pull_remote="origin"
  fi
  pull_url="$(git remote get-url "$pull_remote" 2>/dev/null || true)"
  if [ -z "$pull_url" ]; then
    warn "没有 upstream remote（$pull_remote），跳过 git pull"
    return 0
  fi
  validate_repo_url "$pull_url"
  if [ "$pull_url" != "$DEFAULT_REPO_URL" ]; then
    warn "remote '$pull_remote' 非官方: $pull_url（将自动拉取并执行其代码）"
  fi

  if [ "$DRY_RUN" = 1 ]; then
    run git pull --ff-only
    return 0
  fi

  if [ ! -f "$SCRIPT_ABS" ]; then
    warn "脚本文件不存在: $SCRIPT_ABS，跳过自更新检测"
    git pull --ff-only || die "git pull 失败。请手动检查并处理后再重试。"
    return 0
  fi

  local before after
  before="$(hash_file "$SCRIPT_ABS")"
  log "git pull --ff-only（remote: $pull_remote）"
  if ! git pull --ff-only; then
    die "git pull 失败。请手动检查并处理后再重试。"
  fi

  if [ ! -f "$SCRIPT_ABS" ]; then
    warn "pull 后脚本文件消失: $SCRIPT_ABS"
    return 0
  fi
  after="$(hash_file "$SCRIPT_ABS")"

  if [ "$before" != "$after" ]; then
    if [ "${FLORRIO_SELF_UPDATED:-0}" = "1" ]; then
      log "脚本已重新加载过，不再自动重跑（避免循环）"
    else
      log "脚本在 pull 后有更新，重新执行新版"
      export FLORRIO_SELF_UPDATED=1
      exec bash "$SCRIPT_ABS" "${ORIGINAL_ARGS[@]}"
    fi
  fi
}

build_config() {
  if [ "$DEBUG" = 1 ]; then printf 'Debug'; else printf 'Release'; fi
}

main() {
  install_missing_tools

  local script_root="" root=""
  if script_root="$(find_repo_root "$SCRIPT_DIR" 2>/dev/null)"; then
    root="$script_root"
  else
    if root="$(find_repo_root "$PWD" 2>/dev/null)"; then
      :
    fi
  fi

  if [ -n "$root" ]; then
    REPO_ROOT="$root"
  else
    if [ "$CONTINUE" = 1 ]; then
      die "--continue 需要在 florrio-world 仓库内运行"
    fi
    check_symlink_dir "$PWD"
    local target="$PWD/$REPO_NAME"
    if [ -d "$target" ]; then
      if git -C "$target" rev-parse --is-inside-work-tree >/dev/null 2>&1; then
        log "使用已有目录: $target"
        REPO_ROOT="$target"
      else
        die "$target 已存在但不是 git 仓库"
      fi
    else
      log "克隆 $REPO_URL → $target"
      if [ "$DRY_RUN" = 1 ]; then
        run git clone -- "$REPO_URL" "$target"
        log "dry-run: 克隆后将执行 $target/build-for-termux.sh"
        exit 0
      fi
      git clone -- "$REPO_URL" "$target" || die "git clone 失败"
      REPO_ROOT="$target"
    fi
  fi

  cd "$REPO_ROOT"
  log "仓库: $REPO_ROOT"
  check_symlink_dir "$REPO_ROOT"

  acquire_build_lock

  pull_with_self_update

  local cfg build_dir cache
  cfg="$(build_config)"
  build_dir="build/world/native"
  cache="$build_dir/CMakeCache.txt"

  verify_build_paths "$REPO_ROOT" "$build_dir"

  local need_configure=0
  if [ -f "$cache" ]; then
    local gen
    gen="$(grep -E '^CMAKE_GENERATOR:INTERNAL=' "$cache" 2>/dev/null | cut -d= -f2 || true)"
    if [ -n "$gen" ] && [ "$gen" != "Ninja Multi-Config" ]; then
      log "检测到旧生成器 '$gen'，清理构建目录"
      run rm -rf -- "$build_dir"
      need_configure=1
    fi
  else
    log "首次构建"
    need_configure=1
  fi

  run npm ci

  if [ "$need_configure" = 1 ]; then
    if [ "$DRY_RUN" != 1 ] && [ -d "$build_dir" ]; then
      rm -rf -- "$build_dir"
    fi
    log "配置 CMake（可能需要几分钟下载 Boost 头文件）"
    run cmake -G "Ninja Multi-Config" -S . -B "$build_dir" -DCMAKE_BUILD_TYPE="$cfg"
  else
    log "增量构建"
  fi

  log "编译（配置 $cfg，并行 $JOBS）"
  if [ "$DRY_RUN" = 1 ]; then
    run cmake --build "$build_dir" --config "$cfg" --parallel "$JOBS"
  else
    local attempt=0
    while true; do
      if cmake --build "$build_dir" --config "$cfg" --parallel "$JOBS"; then
        break
      fi
      attempt=$((attempt + 1))
      if [ "$attempt" -gt "$RETRIES" ]; then
        die "构建失败（已重试 $RETRIES 次）。修复后重跑本脚本将自动断点续跑。"
      fi
      log "构建失败，第 $attempt/$RETRIES 次重试..."
    done
  fi

  log "更新 world_host 软链接"
  run ln -sfn -- "$cfg/world_host" "$build_dir/world_host"

  log "构建完成"
  printf '启动: cd %q && npm start\n' "$REPO_ROOT"

  cleanup_bootstrap
}

main "$@"
