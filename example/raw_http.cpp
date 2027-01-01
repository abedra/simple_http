#include <curl/curl.h>
#include <iostream>
#include <memory>
#include <string>

static size_t write_callback(char *contents, size_t size, size_t nmemb,
                             void *userp) noexcept {
  try {
    static_cast<std::string *>(userp)->append(contents, size * nmemb);
    return size * nmemb;
  } catch (...) {
    return 0;
  }
}

int main(int argc, char **argv) {
  std::unique_ptr<CURL, decltype(&curl_easy_cleanup)>
      curl(curl_easy_init(), curl_easy_cleanup);
  if (!curl) {
    std::cerr << "ERROR: could not initialize libcurl" << std::endl;
    return 1;
  }

  std::string body_buffer;
  CURLcode res = CURLE_OK;
  auto set_option = [&](CURLoption option, auto value) {
    if (res == CURLE_OK) {
      res = curl_easy_setopt(curl.get(), option, value);
    }
  };

  set_option(CURLOPT_URL, argc > 1 ? argv[1] : "https://example.com");
  set_option(CURLOPT_WRITEFUNCTION, write_callback);
  set_option(CURLOPT_WRITEDATA, &body_buffer);

  if (res == CURLE_OK) {
    res = curl_easy_perform(curl.get());
  }
  if (res != CURLE_OK) {
    std::cerr << "ERROR: " << curl_easy_strerror(res) << std::endl;
    return 1;
  }

  long status_code = 0;
  res = curl_easy_getinfo(curl.get(), CURLINFO_RESPONSE_CODE, &status_code);
  if (res != CURLE_OK) {
    std::cerr << "ERROR: " << curl_easy_strerror(res) << std::endl;
    return 1;
  }
  if (status_code != 200) {
    std::cerr << "ERROR: expected response code of 200, but got "
              << status_code << std::endl;
    return 1;
  }

  std::cout << body_buffer << std::endl;
}
