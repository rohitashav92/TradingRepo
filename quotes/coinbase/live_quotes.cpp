#include "live_quotes.hpp"
#include <curl/curl.h>
#include <memory>
#include <nlohmann/json.hpp>
#include <stdexcept>

static size_t collectResponse(char* data, size_t size, size_t count, void* output)
{
    static_cast<std::string*>(output)->append(data, size * count);
    return size * count;
}

int64_t parseCoinbasePrice(const std::string& price)
{
    std::string whole;
    std::string fraction;
    bool afterDot = false;

    for (char c : price) {
        if (c == '.' && !afterDot) {
            afterDot = true;
        } else if (c < '0' || c > '9') {
            throw std::runtime_error("Invalid Coinbase price");
        } else if (!afterDot) {
            whole += c;
        } else if (fraction.size() < 5) {
            fraction += c;
        } else if (c != '0') {
            throw std::runtime_error("Price exceeds five decimal places");
        }
    }

    if (whole.empty() && fraction.empty())
        throw std::runtime_error("Empty Coinbase price");

    // "123.45" becomes "123" + "45000" without floating-point rounding.
    while (fraction.size() < 5)
        fraction += '0';

    return std::stoll(whole + fraction);
}

Quote fetchCoinbaseQuote(const std::string& symbol)
{
    if (symbol.empty() || symbol.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-") != std::string::npos)
        throw std::invalid_argument("Use a Coinbase symbol such as BTC-USD");

    std::string url = "https://api.exchange.coinbase.com/products/" + symbol + "/book?level=1";
    std::string response;
    std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> curl(curl_easy_init(), curl_easy_cleanup);
    if (!curl) throw std::runtime_error("Could not initialize curl");

    curl_easy_setopt(curl.get(), CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl.get(), CURLOPT_USERAGENT, "mini-trading-system/1.0");
    curl_easy_setopt(curl.get(), CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl.get(), CURLOPT_FAILONERROR, 1L);
    curl_easy_setopt(curl.get(), CURLOPT_WRITEFUNCTION, collectResponse);
    curl_easy_setopt(curl.get(), CURLOPT_WRITEDATA, &response);
    auto result = curl_easy_perform(curl.get());
    if (result != CURLE_OK) throw std::runtime_error(curl_easy_strerror(result));

    auto book = nlohmann::json::parse(response);
    return Quote{parseCoinbasePrice(book.at("bids").at(0).at(0).get<std::string>()),
                 parseCoinbasePrice(book.at("asks").at(0).at(0).get<std::string>()),
                 book.at("sequence").get<uint64_t>(), symbol};
}
