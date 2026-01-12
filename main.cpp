#include <iostream>
#include <memory>
#include <string>
#include "httplib.h"

int main() {
    auto svr = std::make_unique<httplib::Server>();

    // 1. New: The "Home" route to stop the 404
    svr->Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("<h1>AI Service is Live!</h1><p>Try <a href='/ask?prompt=Hello'>/ask</a></p>", "text/html");
    });

    // 2. Your existing Health route
    svr->Get("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("OK", "text/plain");
    });

    // 3. Your existing AI logic
    svr->Get("/ask", [](const httplib::Request& req, httplib::Response& res) {
        auto prompt = req.get_param_value("prompt");
        res.set_content("C++ Core received: " + prompt, "text/plain");
    });

    std::cout << "Server starting on http://0.0.0.0:8080...\n";
    svr->listen("0.0.0.0", 8080);
    return 0;
}