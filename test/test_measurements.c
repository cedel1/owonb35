#define main owonb35_application_main
#include "../owonb35.c"
#undef main

#include <assert.h>
#include <unistd.h>

static uint16_t reading[3];

static char *capture_reading(void) {
    FILE *capture = tmpfile();
    assert(capture != NULL);

    fflush(stdout);
    const int saved_stdout = dup(STDOUT_FILENO);
    assert(saved_stdout >= 0);
    assert(dup2(fileno(capture), STDOUT_FILENO) >= 0);

    display_reading(reading);
    fflush(stdout);

    assert(dup2(saved_stdout, STDOUT_FILENO) >= 0);
    close(saved_stdout);

    char *output = calloc(128, sizeof(char));
    assert(output != NULL);
    rewind(capture);
    const size_t length = fread(output, sizeof(char), 127, capture);
    output[length] = '\0';
    fclose(capture);

    return output;
}

static void reset_output_options(void) {
    format = space;
    timestamp = none;
    units = 0;
    show_units = 0;
    low_battery = 0;
}

/* A positive raw reading is rendered as a signed, two-decimal measurement. */
static void test_positive_measurement(void) {
    reset_output_options();
    reading[0] = 0xf022;
    reading[1] = 0;
    reading[2] = 1234;

    char *output = capture_reading();
    assert(strcmp(output, " 12.34\n") == 0);
    free(output);
}

/* The sign bit in the raw value produces a negative measurement. */
static void test_signed_magnitude_measurement(void) {
    reset_output_options();
    reading[0] = 0xf022;
    reading[1] = 0;
    reading[2] = 0x8005;

    char *output = capture_reading();
    assert(strcmp(output, "-0.05\n") == 0);
    free(output);
}

/* Selecting the millivolt unit scales the displayed value accordingly. */
static void test_unit_conversion(void) {
    reset_output_options();
    units = 3;
    reading[0] = 0xf023;
    reading[1] = 0;
    reading[2] = 1234;

    char *output = capture_reading();
    assert(strcmp(output, " 1234\n") == 0);
    free(output);
}

/* An overload status is shown instead of formatting the raw measurement. */
static void test_overload_output(void) {
    reset_output_options();
    reading[0] = 0xf024;
    reading[1] = 0;
    reading[2] = 1234;

    char *output = capture_reading();
    assert(strcmp(output, "Overload\n") == 0);
    free(output);
}

/* JSON output includes the numeric measurement and requested unit label. */
static void test_json_output(void) {
    reset_output_options();
    format = json;
    show_units = 1;
    reading[0] = 0xf022;
    reading[1] = 0;
    reading[2] = 1234;

    char *output = capture_reading();
    assert(strcmp(output, "{\"measurement\": 12.34, \"units\":\"Vdc\", \"type\":\"\" }\n") == 0);
    free(output);
}

/* CSV output separates the value, units, and active measurement type flags. */
static void test_csv_output_with_type_flags(void) {
    reset_output_options();
    format = csv;
    show_units = 1;
    reading[0] = 0xf022;
    reading[1] = 0x33;
    reading[2] = 1234;

    char *output = capture_reading();
    assert(strcmp(output, " 12.34,Vdc,Δ minmaxhold\n") == 0);
    free(output);
}

/* JSON output remains a measurement-only object when units are disabled. */
static void test_json_output_without_units(void) {
    reset_output_options();
    format = json;
    reading[0] = 0xf022;
    reading[1] = 0;
    reading[2] = 1234;

    char *output = capture_reading();
    assert(strcmp(output, "{\"measurement\": 12.34 }\n") == 0);
    free(output);
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    test_positive_measurement();
    test_signed_magnitude_measurement();
    test_unit_conversion();
    test_overload_output();
    test_json_output();
    test_csv_output_with_type_flags();
    test_json_output_without_units();
    puts("Measurement tests passed");
    return 0;
}
