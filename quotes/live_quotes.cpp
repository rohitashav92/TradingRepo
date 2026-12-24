#include "live_quotes.hpp"
#include <curl/curl.h>
#include <memory>
#include <nlohmann/json.hpp>

static size_t collectResponse(char* data, size_t size, size_t count, void* output)
{
    static_cast<std::string*>(output)->append(data, size * count);
    return size * count;
}

// Example: "5.12" becomes 512000 without floating-point rounding.
static int64_t priceUnits(std::string price)
{
    auto dot = price.find('.');
    size_t decimals = 0;
    if (dot != std::string::npos) {
        while (price.back() == '0') price.pop_back();
        decimals = price.size() - dot - 1;
        price.erase(dot, 1);
    }
    if (price.empty() || decimals > 5 || price.find_first_not_of("0123456789") != std::string::npos)
        throw std::runtime_error("Expected a price with up to five decimal places");
    return std::stoll(price.append(5 - decimals, '0'));
}

Quote getQuote(const std::string& symbol)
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
    return Quote{priceUnits(book.at("bids").at(0).at(0).get<std::string>()),
                 priceUnits(book.at("asks").at(0).at(0).get<std::string>()),
                 book.at("sequence").get<uint64_t>(), symbol};
}
