#include <catch2/catch_test_macros.hpp>
#include "../simple_http.hpp"

TEST_CASE("Predicates")
{
  SECTION("eq")
  {
    SimpleHttp::Predicate<int> subject = SimpleHttp::eq(1);

    CHECK(subject(1));
    CHECK(!subject(2));
  }

  SECTION("between_inclusive")
  {
    SimpleHttp::Predicate<int> subject = SimpleHttp::between_inclusive(1, 10);

    CHECK(subject(1));
    CHECK(subject(5));
    CHECK(subject(10));
    CHECK(!subject(0));
    CHECK(!subject(11));
  }

  SECTION("logical_or")
  {
    SimpleHttp::Predicate<int> subject = SimpleHttp::logical_or(1, 2);

    CHECK(subject(1));
    CHECK(subject(2));
    CHECK(!subject(3));
    CHECK(!subject(-1));
    CHECK(!subject(-2));
  }

  SECTION("informational")
  {
    SimpleHttp::Predicate<SimpleHttp::HttpStatusCode> informational = SimpleHttp::informational();

    CHECK(informational(SimpleHttp::CONTINUE));
    CHECK(informational(SimpleHttp::PROCESSING));
    CHECK(informational(SimpleHttp::EARLY_HINTS));
    CHECK(informational(SimpleHttp::HttpStatusCode{199}));
    CHECK(!informational(SimpleHttp::HttpStatusCode{99}));
    CHECK(!informational(SimpleHttp::HttpStatusCode{200}));
    CHECK(!informational(SimpleHttp::OK));
  }

  SECTION("successful")
  {
    SimpleHttp::Predicate<SimpleHttp::HttpStatusCode> successful = SimpleHttp::successful();

    CHECK(successful(SimpleHttp::OK));
    CHECK(successful(SimpleHttp::IM_USED));
    CHECK(successful(SimpleHttp::NO_CONTENT));
    CHECK(!successful(SimpleHttp::INTERNAL_SERVER_ERROR));

    CHECK(successful(SimpleHttp::HttpStatusCode{209}));
    CHECK(successful(SimpleHttp::HttpStatusCode{299}));
    CHECK(!successful(SimpleHttp::HttpStatusCode{300}));
  }

  SECTION("redirect")
  {
    SimpleHttp::Predicate<SimpleHttp::HttpStatusCode> redirect = SimpleHttp::redirect();

    CHECK(redirect(SimpleHttp::MULTIPLE_CHOICE));
    CHECK(redirect(SimpleHttp::TEMPORARY_REDIRECT));
    CHECK(redirect(SimpleHttp::PERMANENT_REDIRECT));
    CHECK(redirect(SimpleHttp::HttpStatusCode{399}));
    CHECK(!redirect(SimpleHttp::HttpStatusCode{299}));
    CHECK(!redirect(SimpleHttp::HttpStatusCode{400}));
    CHECK(!redirect(SimpleHttp::OK));
  }

  SECTION("client error")
  {
    SimpleHttp::Predicate<SimpleHttp::HttpStatusCode> client_error = SimpleHttp::client_error();

    CHECK(client_error(SimpleHttp::BAD_REQUEST));
    CHECK(client_error(SimpleHttp::PAYMENT_REQUIRED));
    CHECK(client_error(SimpleHttp::UNAVAILABLE_FOR_LEGAL_REASONS));
    CHECK(client_error(SimpleHttp::HttpStatusCode{499}));
    CHECK(!client_error(SimpleHttp::HttpStatusCode{399}));
    CHECK(!client_error(SimpleHttp::HttpStatusCode{500}));
    CHECK(!client_error(SimpleHttp::OK));
  }

  SECTION("server error")
  {
    SimpleHttp::Predicate<SimpleHttp::HttpStatusCode> server_error = SimpleHttp::server_error();

    CHECK(server_error(SimpleHttp::INTERNAL_SERVER_ERROR));
    CHECK(server_error(SimpleHttp::GATEWAY_TIMEOUT));
    CHECK(server_error(SimpleHttp::NETWORK_AUTHENTICATION_REQUIRED));
    CHECK(server_error(SimpleHttp::HttpStatusCode{599}));
    CHECK(!server_error(SimpleHttp::HttpStatusCode{499}));
    CHECK(!server_error(SimpleHttp::HttpStatusCode{600}));
    CHECK(!server_error(SimpleHttp::OK));
  }
}

TEST_CASE("Trimming") {
  SECTION("Left Trim")
  {
    std::string candidate = "\n  test";
    CHECK(candidate != "test");
    CHECK(SimpleHttp::left_trim(candidate) == "test");
  }

  SECTION("Right Trim")
  {
    std::string candidate = "test \r\n";
    CHECK(candidate != "test");
    CHECK(SimpleHttp::right_trim(candidate) == "test");
  }

  SECTION("Trim")
  {
    std::string candidate = "\v test \f";
    CHECK(candidate != "test");
    CHECK(SimpleHttp::trim(candidate) == "test");
  }

  SECTION("Only trims at the outermost parts")
  {
    std::string candidate = "\t the \n thing \r works \v in \r\n  ways \f\f\n";
    CHECK(SimpleHttp::trim(candidate) == "the \n thing \r works \v in \r\n  ways");
  }
}

TEST_CASE("PathSegments") {
  SECTION("Path segments to_string no segments")
  {
    CHECK(SimpleHttp::PathSegments{}.to_string().empty());
  }

  SECTION("Path segments to_string one segment")
  {
    SimpleHttp::PathSegments segments{{SimpleHttp::PathSegment{"one"}}};
    CHECK(segments.to_string() == "/one");
  }

  SECTION("Path segments to_string multiple segment")
  {
    SimpleHttp::PathSegments segments{{
      SimpleHttp::PathSegment{"one"},
      SimpleHttp::PathSegment{"two"}
    }};

    CHECK(segments.to_string() == "/one/two");
  }
}

TEST_CASE("HttpUrl") {
  SECTION("path_segments parsed constructor, no segments")
  {
    SimpleHttp::HttpUrl url{"https://example.com"};
    CHECK(url.path_segments().value().empty());
    CHECK(url.path_segments().to_string().empty());
  }

  SECTION("path_segments parsed constructor, one segment")
  {
    SimpleHttp::HttpUrl url{"https://example.com/one"};
    // This exposes the lack of complete parsing when constructed with a string value
    CHECK(url.path_segments().value().empty());
    CHECK(url.path_segments().to_string().empty());
  }

  SECTION("path_segments parsed constructor, one segment")
  {
    SimpleHttp::HttpUrl url{"https://example.com/one/two"};
    // This exposes the lack of complete parsing when constructed with a string value
    CHECK(url.path_segments().value().empty());
    CHECK(url.path_segments().to_string().empty());
  }

  SECTION("Fully constructed, multiple segments")
  {
    SimpleHttp::HttpUrl url = SimpleHttp::HttpUrl()
        .with_protocol(SimpleHttp::Protcol{"https"})
        .with_host(SimpleHttp::Host{"example.com"})
        .with_path_segments(SimpleHttp::PathSegments{{
          SimpleHttp::PathSegment{"one"},
          SimpleHttp::PathSegment{"two"}
        }});

    CHECK(url.path_segments().to_string() == "/one/two");
  }

  SECTION("value, when constructed with a string")
  {
    CHECK(SimpleHttp::HttpUrl{"http://example.com"}.value() == "http://example.com");
  }
}

TEST_CASE("QueryParameters")
{
  SECTION("Empty") {
    SimpleHttp::QueryParameters parameters;
    CHECK(parameters.to_string().empty());
  }

  SECTION("Single")
  {
    SimpleHttp::QueryParameters parameters{{
      {SimpleHttp::QueryParameterKey{"first"}, SimpleHttp::QueryParameterValue{"simple"}},
    }};
    CHECK(parameters.to_string() == "?first=simple");
  }

  SECTION("Multiple")
  {
    SimpleHttp::QueryParameters parameters{{
      {SimpleHttp::QueryParameterKey{"first"}, SimpleHttp::QueryParameterValue{"simple"}},
      {SimpleHttp::QueryParameterKey{"last"}, SimpleHttp::QueryParameterValue{"http"}}
    }};
    CHECK(parameters.to_string() == "?first=simple&last=http");
  }
}

TEST_CASE("HttpResult")
{
  SimpleHttp::HttpSuccess success{
    SimpleHttp::HttpResponse{
      SimpleHttp::OK,
      SimpleHttp::HttpResponseHeaders{SimpleHttp::Headers{}},
      SimpleHttp::HttpResponseBody{}}};
  SimpleHttp::HttpFailure semanticFailure{
      SimpleHttp::HttpResponse{
        SimpleHttp::BAD_REQUEST,
        SimpleHttp::HttpResponseHeaders{SimpleHttp::Headers{}},
        SimpleHttp::HttpResponseBody{}}};
  SimpleHttp::HttpFailure connectionFailure{SimpleHttp::HttpConnectionFailure{"failure"}};

  SECTION("Failure")
  {
    SimpleHttp::HttpResult result{semanticFailure};
    CHECK(result.failure() == std::optional<SimpleHttp::HttpFailure>{semanticFailure});
    result.template match<void>(
        [&semanticFailure](const SimpleHttp::HttpFailure &f){
          CHECK(f == semanticFailure);
        },
        [](const SimpleHttp::HttpSuccess &s){
          FAIL("Got Successful Response: " << s.value());
        }
    );
  }

  SECTION("Success")
  {
    SimpleHttp::HttpResult result{success};
    CHECK(result.success() == std::optional<SimpleHttp::HttpSuccess>{success});
    result.template match<void>(
        [](const SimpleHttp::HttpFailure &f){
          f.template match<void>(
              [](const SimpleHttp::HttpConnectionFailure &cf) {
                FAIL("Connection Failure: " << cf.value());
              },
              [](const SimpleHttp::HttpResponse &sf) {
                FAIL("Got Failure Response: " << sf);
              }
          );
        },
        [&success](const SimpleHttp::HttpSuccess &s){
          CHECK(s == success);
        }
    );
  }
}
TEST_CASE("Changing a structured URL updates its value") {
  SimpleHttp::HttpUrl url{SimpleHttp::Protcol{"https"}, SimpleHttp::Host{"example.com"}};
  static_cast<void>(url.with_path_segments(
      SimpleHttp::PathSegments{{SimpleHttp::PathSegment{"users"}}}));
  CHECK(url.value() == "https://example.com/users");
}
