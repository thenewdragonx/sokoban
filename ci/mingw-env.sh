# Source in Git Bash. Preserve Python, Git and CMake, remove competing compiler paths.
mingw=/c/msys64/mingw64/bin
[[ -x "$mingw/g++.exe" ]] || return 1
clean=''
IFS=: read -ra entries <<< "$PATH"
for entry in "${entries[@]}"; do
 case "${entry,,}" in *mingw*|*ucrt64*|*clang64*|*qt*/bin|*/msys64/usr/bin) continue;; esac
 clean="$clean:$entry"
done
export PATH="$mingw${clean}"
export CC="$mingw/gcc.exe" CXX="$mingw/g++.exe"
[[ $(g++ -dumpmachine) == x86_64-w64-mingw32 ]] || return 1
for tool in gcc g++ windres objdump; do [[ $(command -v "$tool") == "$mingw/"* ]] || return 1; done
printf 'C:/msys64/mingw64/bin\n' >> "$GITHUB_PATH"
