#include "io/yaml_parser.h"
#include "utils/testing_framework.h"

using namespace qc::io;

TEST_CASE(YamlParser, ParsesSimpleMap) {
    std::string input = "gene: HTR2A\nvariant: rs123";
    auto res = YamlParser::parse(input);
    
    ASSERT_TRUE(std::holds_alternative<JsonValue>(res));
    auto obj = std::get<JsonValue>(res).as_object();
    ASSERT_EQUAL(obj.at("gene").as_string(), "HTR2A");
    ASSERT_EQUAL(obj.at("variant").as_string(), "rs123");
}

TEST_CASE(YamlParser, ParsesSimpleList) {
    std::string input = "- A\n- C\n- G\n- T";
    auto res = YamlParser::parse(input);
    
    ASSERT_TRUE(std::holds_alternative<JsonValue>(res));
    auto arr = std::get<JsonValue>(res).as_array();
    ASSERT_EQUAL(arr.size(), 4);
    ASSERT_EQUAL(arr[0].as_string(), "A");
    ASSERT_EQUAL(arr[3].as_string(), "T");
}

TEST_CASE(YamlParser, ParsesNestedStructures) {
    std::string input = "genome:\n  chr1:\n    - G1\n    - G2\n  chr2: G3";
    auto res = YamlParser::parse(input);
    
    if (std::holds_alternative<ParseError>(res)) {
        auto err = std::get<ParseError>(res);
        std::cerr << "YAML Parse Error: " << err.message << " at line " << err.line << std::endl;
    }
    ASSERT_TRUE(std::holds_alternative<JsonValue>(res));
    auto root = std::get<JsonValue>(res).as_object();
    auto genome = root.at("genome").as_object();
    auto chr1 = genome.at("chr1").as_array();
    ASSERT_EQUAL(chr1.size(), 2);
    ASSERT_EQUAL(chr1[0].as_string(), "G1");
    ASSERT_EQUAL(genome.at("chr2").as_string(), "G3");
}
