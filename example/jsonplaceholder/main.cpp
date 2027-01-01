#include <iostream>
#include <limits>
#include <string>
#include <variant>
#include <nlohmann/json.hpp>
#include <simple_http.hpp>

struct Failure final {
  std::string url;
  std::string value;
};

struct Id final {
  int value;
};

int main(int argc, char **argv) {
  SimpleHttp::Client client;
  SimpleHttp::HttpUrl url{argc > 1 ? argv[1]
      : "https://jsonplaceholder.typicode.com/users"};
  using Result = std::variant<Failure, Id>;

  auto result = client.get(url).match<Result>(
      [&url](const SimpleHttp::HttpFailure &failure) {
        return failure.match<Result>(
            [&url](const SimpleHttp::HttpConnectionFailure &connectionFailure) {
              return Failure{url.value(), connectionFailure.value()};
            },
            [&url](const SimpleHttp::HttpResponse &semanticFailure) {
              return Failure{url.value(), "HTTP " + semanticFailure.status.to_string()};
            });
      },
      [&url](const SimpleHttp::HttpSuccess &success) -> Result {
        try {
          const auto parsed = nlohmann::json::parse(success.body().value());
          const auto &id = parsed.at(0).at("id");
          if (!id.is_number_integer() || id < 0 ||
              id > std::numeric_limits<int>::max()) {
            return Failure{url.value(), "Invalid user ID"};
          }
          return Id{id.get<int>()};
        } catch (const nlohmann::json::exception &error) {
          return Failure{url.value(), error.what()};
        }
      });

  if (const auto *failure = std::get_if<Failure>(&result)) {
    std::cerr << "Failed HTTP request for <" << failure->url
              << ">: " << failure->value << std::endl;
    return 1;
  }
  std::cout << "Result: " << std::get<Id>(result).value << std::endl;
}
