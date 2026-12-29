/* interval between updates (in ms) */
const unsigned int interval = 1000;

/* text to show if no value can be retrieved */
static const char unknown_str[] = "N/A";

/* maximum output string length */
#define MAXLEN 2048

static const struct arg args[] = {
    /* function      format             argument */

    { run_command,   "[vol:%s] ",       "amixer sget Master 2>/dev/null | awk -F'[][]' '/%/ {print $2; exit}'" },
    { ram_perc,      "[mem:%s%%] ",     NULL },
    { cpu_perc,      "[cpu:%s%%] // ",  NULL },
    { datetime,      "%s",              "%a %d %b %H:%M" },
};
