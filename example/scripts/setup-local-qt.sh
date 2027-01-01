#!/usr/bin/env bash
# نصب محلی (بدون sudo) ابزارهای Qt 6 dev + CMake + Ninja روی Ubuntu/Debian
# استفاده: bash scripts/setup-local-qt.sh
set -euo pipefail

PREFIX="${QT_DEV_PREFIX:-$HOME/.local/opt/qt6-dev}"
BIN_DIR="${QT_DEV_BIN_DIR:-$HOME/.local/bin}"
DEB_DIR="$(mktemp -d)"
trap 'rm -rf "$DEB_DIR"' EXIT

if ! command -v apt-get >/dev/null 2>&1 || ! command -v dpkg-deb >/dev/null 2>&1; then
  echo "این اسکریپت برای Ubuntu/Debian (apt + dpkg-deb) است." >&2
  exit 1
fi

echo "در حال دانلود بسته‌ها در $DEB_DIR ..."
(
  cd "$DEB_DIR"
  apt-get download \
    qt6-base-dev \
    qt6-base-dev-tools \
    qmake6 \
    cmake \
    cmake-data \
    ninja-build \
    librhash1 \
    libjsoncpp26
)

echo "در حال استخراج در $PREFIX ..."
mkdir -p "$PREFIX"
for deb in "$DEB_DIR"/*.deb; do
  dpkg-deb -x "$deb" "$PREFIX"
done

LIB_DIR="$PREFIX/usr/lib/x86_64-linux-gnu"
QT_CMAKE_DIR="$LIB_DIR/cmake"
QT_BIN_DIR="$PREFIX/usr/bin"
QT_LIBEXEC_DIR="$PREFIX/usr/lib/qt6/libexec"

# کتابخانه‌های runtime از سیستم لینک می‌شوند (فقط symlinkهایی که dev package انتظار دارد)
ln -sf /usr/lib/x86_64-linux-gnu/libQt6*.so.6* "$LIB_DIR/" 2>/dev/null || true

mkdir -p "$BIN_DIR"

# cmake wrapper: مسیر Qt، کتابخانه‌ها و CMAKE_PREFIX_PATH را خودکار تنظیم می‌کند
cat > "$BIN_DIR/cmake" <<EOF
#!/usr/bin/env bash
export LD_LIBRARY_PATH="$LIB_DIR\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH}"
export PATH="$QT_LIBEXEC_DIR:$QT_BIN_DIR:\$PATH"
export CMAKE_PREFIX_PATH="$QT_CMAKE_DIR\${CMAKE_PREFIX_PATH:+:\$CMAKE_PREFIX_PATH}"
exec "$QT_BIN_DIR/cmake" "\$@"
EOF
chmod +x "$BIN_DIR/cmake"

cat > "$BIN_DIR/ctest" <<EOF
#!/usr/bin/env bash
export LD_LIBRARY_PATH="$LIB_DIR\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH}"
exec "$QT_BIN_DIR/ctest" "\$@"
EOF
chmod +x "$BIN_DIR/ctest"

ln -sf "$QT_BIN_DIR/ninja" "$BIN_DIR/ninja"

echo "نصب محلی کامل شد."
echo "  Qt/CMake: $PREFIX"
echo "  Wrappers: $BIN_DIR/{cmake,ctest,ninja}"
echo "اگر $BIN_DIR در PATH نیست: export PATH=\"$BIN_DIR:\$PATH\""
echo "سپس:"
echo "  cd qt-todo-app"
echo "  cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release"
echo "  cmake --build build"
echo "  ctest --test-dir build --output-on-failure"
echo "  ./build/qt-todo-app"
