IFS=: # set colon as separator
for dir in $PATH; do
  [ -d "$dir" ] && find "$dir" -maxdepth 1 -type f -executable 2>/dev/null
done

