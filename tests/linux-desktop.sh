#!/bin/bash
# Smoke test in an isolated XDG tree, without a display or a Grace build.
set -eu
unset CDPATH
script=$(cd "$(dirname "$0")"/../scripts && pwd)/linux-desktop
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
export HOME=$tmp XDG_DATA_HOME="$tmp/user data" XDG_DATA_DIRS="$tmp/system"
export XDG_CONFIG_HOME=$tmp/config
mkdir -p "$XDG_DATA_DIRS" "$XDG_CONFIG_HOME"
cd "$tmp"
ln -s /bin/true "my xmgrace"
printf '[Default Applications]\napplication/x-grace=grace.desktop\n' > config/mimeapps.list
sha256sum config/mimeapps.list > original
entry="$XDG_DATA_HOME/applications/regrace.desktop"
mime=mime/application/x-grace.xml
icon=icons/hicolor/scalable/mimetypes/application-x-grace.svg

"$script" install "my xmgrace"
desktop-file-validate "$entry"
grep -Fxq "Exec=\"$tmp/my xmgrace\" %f" "$entry"
test -f "$XDG_DATA_HOME/$mime"
test -f "$XDG_DATA_HOME/$icon"
grep -Fq 'application/x-grace:*.agr' "$XDG_DATA_HOME/mime/globs"

# A distribution package installed later should take over the fallbacks.
for file in "$mime" "$icon"; do
    install -Dm644 "$XDG_DATA_HOME/$file" "$XDG_DATA_DIRS/$file"
    sha256sum "$XDG_DATA_DIRS/$file" >> original
done
"$script" install /bin/true
test ! -e "$XDG_DATA_HOME/$mime"
test ! -e "$XDG_DATA_HOME/$icon"
"$script" uninstall
test ! -e "$entry"
test ! -e "$XDG_DATA_HOME/icons/hicolor/scalable/apps/regrace.svg"
"$script" uninstall

"$script" install /bin/true
echo '# user edit' >> "$entry"
if "$script" install /bin/true 2>/dev/null; then exit 1; fi
"$script" uninstall
grep -Fxq '# user edit' "$entry"
sha256sum -c original
