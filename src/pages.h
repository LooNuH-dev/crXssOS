#pragma once

// A menu page. draw() paints above the bottom bar into an already cleared
// buffer; action() handles the two-button hold, nullptr if the page has none.
struct Page {
    const char* title;
    void (*draw)();
    void (*action)();
};

extern const Page PAGE_TEMP;
extern const Page PAGE_SETTINGS;
extern const Page PAGE_ABOUT;
