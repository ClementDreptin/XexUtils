#include <XexUtils.h>
#include <cstdint>
#include <string>

#include "../TestRunner.h"

using namespace XexUtils;
using namespace TestRunner;

void Http()
{
    const uint8_t ISRGRootX2_DN[] = {
        0x30, 0x4F, 0x31, 0x0B, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13,
        0x02, 0x55, 0x53, 0x31, 0x29, 0x30, 0x27, 0x06, 0x03, 0x55, 0x04, 0x0A,
        0x13, 0x20, 0x49, 0x6E, 0x74, 0x65, 0x72, 0x6E, 0x65, 0x74, 0x20, 0x53,
        0x65, 0x63, 0x75, 0x72, 0x69, 0x74, 0x79, 0x20, 0x52, 0x65, 0x73, 0x65,
        0x61, 0x72, 0x63, 0x68, 0x20, 0x47, 0x72, 0x6F, 0x75, 0x70, 0x31, 0x15,
        0x30, 0x13, 0x06, 0x03, 0x55, 0x04, 0x03, 0x13, 0x0C, 0x49, 0x53, 0x52,
        0x47, 0x20, 0x52, 0x6F, 0x6F, 0x74, 0x20, 0x58, 0x32
    };

    const uint8_t ISRGRootX2_Q[] = {
        0x04, 0xCD, 0x9B, 0xD5, 0x9F, 0x80, 0x83, 0x0A, 0xEC, 0x09, 0x4A, 0xF3,
        0x16, 0x4A, 0x3E, 0x5C, 0xCF, 0x77, 0xAC, 0xDE, 0x67, 0x05, 0x0D, 0x1D,
        0x07, 0xB6, 0xDC, 0x16, 0xFB, 0x5A, 0x8B, 0x14, 0xDB, 0xE2, 0x71, 0x60,
        0xC4, 0xBA, 0x45, 0x95, 0x11, 0x89, 0x8E, 0xEA, 0x06, 0xDF, 0xF7, 0x2A,
        0x16, 0x1C, 0xA4, 0xB9, 0xC5, 0xC5, 0x32, 0xE0, 0x03, 0xE0, 0x1E, 0x82,
        0x18, 0x38, 0x8B, 0xD7, 0x45, 0xD8, 0x0A, 0x6A, 0x6E, 0xE6, 0x00, 0x77,
        0xFB, 0x02, 0x51, 0x7D, 0x22, 0xD8, 0x0A, 0x6E, 0x9A, 0x5B, 0x77, 0xDF,
        0xF0, 0xFA, 0x41, 0xEC, 0x39, 0xDC, 0x75, 0xCA, 0x68, 0x07, 0x0C, 0x1F,
        0xEA
    };

    Describe("Http::Client::Get(const std::string &)");

    It("sends a GET request over HTTP", []() {
        Http::Client client;
        auto response = client.Get("http://httpbin.org/get?param=value");

        TEST_EQ(response.HasValue(), true);
        TEST_EQ(response->Status, 200);
        TEST_NEQ(response->BodyAsString().find("\"param\": \"value\""), std::string::npos);
    });

    It("sends a GET request over HTTPS", [&]() {
        Http::Client client;
        client.AddECTrustAnchor(ISRGRootX2_DN, sizeof(ISRGRootX2_DN), ISRGRootX2_Q, sizeof(ISRGRootX2_Q), Socket::Curve_secp384r1);

        auto response = client.Get("https://httpbin.org/get?param=value");

        TEST_EQ(response.HasValue(), true);
        TEST_EQ(response->Status, 200);
        TEST_NEQ(response->BodyAsString().find("\"param\": \"value\""), std::string::npos);
    });

    It("follows redirects", []() {
        Http::Client client;

        std::string url = "http://httpbin.org/redirect-to?url=http%3A%2F%2Fhttpbin.org%2Fstatus%2F200";
        auto response = client.Get(url);

        TEST_EQ(response.HasValue(), true);
        TEST_EQ(response->Status, 200);
    });

    Describe("Http::Client::Post(const std::string &, const std::string &)");

    It("sends a POST request over HTTP", []() {
        Http::Client client;
        auto response = client.Post("http://httpbin.org/post", "my custom body");

        TEST_EQ(response.HasValue(), true);
        TEST_EQ(response->Status, 200);
        TEST_NEQ(response->BodyAsString().find("\"data\": \"my custom body\""), std::string::npos);
    });

    It("sends a POST request over HTTPS", [&]() {
        Http::Client client;
        client.AddECTrustAnchor(ISRGRootX2_DN, sizeof(ISRGRootX2_DN), ISRGRootX2_Q, sizeof(ISRGRootX2_Q), Socket::Curve_secp384r1);

        auto response = client.Post("https://httpbin.org/post", "my custom body");

        TEST_EQ(response.HasValue(), true);
        TEST_EQ(response->Status, 200);
        TEST_NEQ(response->BodyAsString().find("\"data\": \"my custom body\""), std::string::npos);
    });

    Describe("Http::Client::SendRequest(const Http::RequestOptions &)");

    It("sends a GET request with custom headers", []() {
        Http::Client client;

        Http::RequestOptions options(*Url::Parse("http://httpbin.org/headers"));
        options.Method = Http::Method_Get;
        options.Headers["X-Custom-Header"] = "CustomValue";
        auto response = client.SendRequest(options);

        TEST_EQ(response.HasValue(), true);
        TEST_EQ(response->Status, 200);
        TEST_NEQ(response->BodyAsString().find("\"X-Custom-Header\": \"CustomValue\""), std::string::npos);
    });

    It("sends a POST request with custom headers", []() {
        Http::Client client;

        Http::RequestOptions options(*Url::Parse("http://httpbin.org/post"));
        options.Method = Http::Method_Post;
        options.Headers["X-Custom-Header"] = "CustomValue";
        auto response = client.SendRequest(options);

        TEST_EQ(response.HasValue(), true);
        TEST_EQ(response->Status, 200);
        TEST_NEQ(response->BodyAsString().find("\"X-Custom-Header\": \"CustomValue\""), std::string::npos);
    });
}
