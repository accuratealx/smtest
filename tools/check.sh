#!/bin/sh
# Cheap sanity checks for the mod: DayZ tools are not available here, so the
# gate catches only edits that obviously break the scripts or config.
set -u
status=0

# Braces and parentheses must balance in every script and in config.cpp
# (strings and // comments are ignored).
for file in config.cpp $(find scripts -name '*.c'); do
	awk -v file="$file" '
		{
			line = $0
			gsub(/\r/, "", line)
			gsub(/"([^"\\]|\\.)*"/, "", line)
			sub(/\/\/.*/, "", line)
			braces += gsub(/\{/, "", line) - gsub(/\}/, "", line)
			parens += gsub(/\(/, "", line) - gsub(/\)/, "", line)
		}
		END {
			if (braces != 0 || parens != 0) {
				printf "%s: unbalanced braces (%d) or parentheses (%d)\n", file, braces, parens
				exit 1
			}
		}' "$file" || status=1
done

# The old MF prefix must not come back (grep exits 2 when a file is missing).
grep -nE '(\b|m_|STR_)MF' config.cpp languagecore/stringtable.csv $(find scripts -name '*.c')
case $? in
	0) echo "leftover MF prefix found"; status=1 ;;
	2) echo "cannot read a checked file"; status=1 ;;
esac

[ "$status" -eq 0 ] && echo "check: ok"
exit "$status"
