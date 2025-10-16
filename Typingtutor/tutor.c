/* tutor.c */
#include "tutor.h"

/* helper: remove trailing newline from fgets */
void chomp(char *s) {
    size_t n = strlen(s);
    if (n == 0) return;
    if (s[n - 1] == '\n') s[n - 1] = '\0';
}

/* compute number of matching characters from start */
int matching_prefix_len(const char *a, const char *b) {
    int i = 0;
    while (a[i] && b[i]) {
        if (a[i] != b[i]) break;
        i++;
    }
    return i;
}

void play_typing_tutor(void) {
    const char *words[] = {
        "the","quick","brown","fox","jumps","over","lazy","dog",
        "keyboard","computer","science","program","language","compile",
        "function","variable","pointer","memory","array","string",
        "debug","development","project","student","challenge","practice",
        "speed","accuracy","performance","typing","tutor","learn","improve",
        "random","time","measure","skill","input","output","system"
    };
    const int word_count = sizeof(words) / sizeof(words[0]);

    srand((unsigned int) time(NULL));

    printf("Simple Typing Tutor (press Enter after typing each word)\n");
    printf("Press Enter to begin...");
    getchar();

    int rounds = DEFAULT_ROUNDS;
    printf("\nHow many words would you like to practice? (Enter for %d): ", DEFAULT_ROUNDS);
    char buf[32];
    if (fgets(buf, sizeof(buf), stdin)) {
        chomp(buf);
        if (strlen(buf) > 0) {
            int r = atoi(buf);
            if (r > 0) rounds = r;
        }
    }

    double total_time_sec = 0.0;
    int total_typed_chars = 0;
    int total_target_chars = 0;
    int total_correct_chars = 0;
    int total_correct_words = 0;

    for (int r = 1; r <= rounds; ++r) {
        const char *target = words[rand() % word_count];
        char input[MAX_WORD_LEN];

        printf("\nWord %d/%d:  %s\n", r, rounds, target);
        printf("Type: ");

        clock_t start = clock();
        if (!fgets(input, sizeof(input), stdin)) input[0] = '\0';
        clock_t end = clock();

        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
        if (elapsed <= 0.0) elapsed = 1e-6;

        chomp(input);

        int target_len = (int)strlen(target);
        int typed_len = (int)strlen(input);
        int matched = matching_prefix_len(target, input);
        int correct_word = (strcmp(target, input) == 0);

        double minutes = elapsed / 60.0;
        int typed_chars = typed_len;
        double wpm = ((double)typed_chars / 5.0) / minutes;

        printf("Time: %.2f sec | Typed chars: %d | WPM (this word): %.2f\n",
               elapsed, typed_chars, wpm);
        printf("Target length: %d | Matched prefix chars: %d | %s\n",
               target_len, matched, correct_word ? "Perfect!" : "Not exact");

        total_time_sec += elapsed;
        total_typed_chars += typed_chars;
        total_target_chars += target_len;
        total_correct_chars += matched;
        total_correct_words += correct_word;
    }

    double total_minutes = total_time_sec / 60.0;
    if (total_minutes <= 0.0) total_minutes = 1e-6;

    double overall_wpm = ((double) total_typed_chars / 5.0) / total_minutes;
    double overall_accuracy_chars = total_target_chars > 0 ? (100.0 * total_correct_chars / total_target_chars) : 0.0;
    double overall_accuracy_words = (100.0 * total_correct_words / rounds);

    printf("\n==== Session Summary ====\n");
    printf("Rounds: %d\n", rounds);
    printf("Total time: %.2f sec\n", total_time_sec);
    printf("Total typed chars: %d\n", total_typed_chars);
    printf("Overall WPM: %.2f\n", overall_wpm);
    printf("Character-level accuracy: %.2f%% (%d/%d chars matched)\n",
           overall_accuracy_chars, total_correct_chars, total_target_chars);
    printf("Word-level accuracy: %.2f%% (%d/%d words correct)\n",
           overall_accuracy_words, total_correct_words, rounds);

    printf("\nThanks for practicing! Keep going to improve speed & accuracy.\n");
}
