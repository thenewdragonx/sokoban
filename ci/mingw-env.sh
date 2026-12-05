# Source in native MSYS2 MINGW64 shell.
[[ ${MSYSTEM:-} == MINGW64 ]] || { echo 'Expected MSYSTEM=MINGW64' >&2; return 1; }
mingw=$(dirname "$(command -v g++)")
[[ -x "$mingw/g++.exe" ]] || { echo "Missing compiler: $mingw" >&2; return 1; }
export PATH="$mingw:/usr/bin:/c/Windows/System32:/c/Windows"
export CC="$mingw/gcc.exe" CXX="$mingw/g++.exe"
for tool in gcc g++ windres objdump cmake ninja python git perl; do command -v "$tool" || return 1; done
[[ $(g++ -dumpmachine) == x86_64-w64-mingw32 ]] || return 1
g++ --version
probe=$(mktemp -d)
printf 'int main(){return 0;}\n' > "$probe/probe.cpp"
g++ -std=c++20 "$probe/probe.cpp" -o "$probe/probe.exe" && "$probe/probe.exe" || return 1
rm -rf "$probe"
cygpath -m "$mingw" >> "$GITHUB_PATH"
