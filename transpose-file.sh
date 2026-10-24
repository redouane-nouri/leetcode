awk '{
    for (i = 1; i <= NF; i++)
        a[i, NR] = $i
    cols = NF
}
END {
    for (i = 1; i <= cols; i++) {
        for (j = 1; j <= NR; j++)
            printf "%s%s", a[i, j], (j == NR ? "\n" : " ")
    }
}' file.txt
