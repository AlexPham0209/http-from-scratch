#include "unity.h"
#include "unity_internals.h"
#include <complex.h>
#include "mime.h"

void setUp() {}

void tearDown() {}

void test_get_mime_type(void) {
    const char* html = "Html";
    const char* css = "Css";
    const char* js = "jS";

    const char* html_mime_type = get_mime_type(html);
    const char* css_mime_type = get_mime_type(css);
    const char* js_mime_type = get_mime_type(js);
    
    TEST_ASSERT_EQUAL_STRING("text/html", html_mime_type);
    TEST_ASSERT_EQUAL_STRING("text/css", css_mime_type);
    TEST_ASSERT_EQUAL_STRING("application/javascript", js_mime_type);
} 

void test_default_mime_type(void) {
    const char* wowza = "wowza";
    const char* wowza_mime_type = get_mime_type(wowza); 
    TEST_ASSERT_EQUAL_STRING("application/octet-stream", wowza_mime_type);
    TEST_ASSERT_EQUAL_STRING("application/octet-stream", get_mime_type(NULL));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_get_mime_type);
    RUN_TEST(test_default_mime_type);
    return UNITY_END();
}