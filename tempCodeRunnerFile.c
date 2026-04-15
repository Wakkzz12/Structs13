int normalizeTime(const char *timeInput) {
    int hours, minutes;

    if (sscanf(timeInput, "%d:%d", &hours, &minutes) != 2) {
        fprintf(stderr, "Invalid time format: %s\n", timeInput);
        return -1;
    }

    if (hours < 0 || hours > 23 || minutes < 0 || minutes >= 60) {
        fprintf(stderr, "Time out of bounds: %s\n", timeInput);
        return -1;
    }

    return hours * 100 + minutes;
}