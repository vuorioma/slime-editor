#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "slime/Error.h"
#include "slime/Printer.h"
#include "slime/Reader.h"

using namespace slime;

namespace {

Form ReadOne(const std::string& text) {
    std::vector<Form> forms = Read(text, "test.slime");
    REQUIRE(forms.size() == 1);
    return forms[0];
}

// The error a text gives, as its message.
std::string ReadError(const std::string& text) {
    try {
        Read(text, "test.slime");
    } catch (const Error& e) {
        CHECK(e.Kind() == ErrorKind::Syntax);
        return e.what();
    }
    FAIL("no error");
    return {};
}

}  // namespace

TEST_CASE("atoms read as their kinds") {
    CHECK(ReadOne("3").kind == FormKind::Int);
    CHECK(ReadOne("-1").number == -1.0);
    CHECK(ReadOne("0.5").kind == FormKind::Float);
    CHECK(ReadOne("1.").kind == FormKind::Float);
    CHECK(ReadOne("1.").number == 1.0);
    CHECK(ReadOne("1e3").number == 1000.0);
    CHECK(ReadOne("-.5").number == -0.5);
    CHECK(ReadOne("+2").number == 2.0);
    CHECK(ReadOne("true").kind == FormKind::Bool);
    CHECK(ReadOne("false").number == 0.0);
    CHECK(ReadOne("\"steel\"").kind == FormKind::String);
    CHECK(ReadOne("\"steel\"").text == "steel");
    CHECK(ReadOne(":round").kind == FormKind::Keyword);
    CHECK(ReadOne(":round").text == "round");
    CHECK(ReadOne("smooth-union").kind == FormKind::Symbol);
    // A lone sign, or a comparison, is a name.
    CHECK(ReadOne("-").IsSymbol("-"));
    CHECK(ReadOne("<=").IsSymbol("<="));
}

TEST_CASE("lists and vectors nest, with locations") {
    Form f = ReadOne("(defn mushroom []\n  (translate [0 0.1 0] (cylinder 0.03 0.2)))");
    CHECK(f.Head() == "defn");
    REQUIRE(f.items.size() == 4);
    CHECK(f.items[2].IsVector());
    CHECK(f.items[2].items.empty());
    const Form& translate = f.items[3];
    CHECK(translate.Head() == "translate");
    CHECK(translate.at.line == 2);
    CHECK(translate.at.column == 3);
    CHECK(translate.items[1].items.size() == 3);
}

TEST_CASE("maps hold keys and values, and print back") {
    Form f = ReadOne("{:color [1 0 0] :roughness 0.4}");
    CHECK(f.IsMap());
    REQUIRE(f.items.size() == 4);
    CHECK(f.items[0].IsKeyword());
    CHECK(f.items[1].IsVector());
    CHECK(Print(f) == "{:color [1 0 0] :roughness 0.4}");
    CHECK(ReadError("{:a 1") == "test.slime:1: syntax error: '{' opened here is never closed");
    CHECK(ReadError("{:a 1)") == "test.slime:1: syntax error: ')' where '}' closes the map at line 1");
}

TEST_CASE("comments and commas are space") {
    std::vector<Form> forms = Read("; a file\n(a, b) ; trailing\n; end", "test.slime");
    REQUIRE(forms.size() == 1);
    CHECK(forms[0].items.size() == 2);
}

TEST_CASE("strings unescape") { CHECK(ReadOne(R"("a \"b\"\n")").text == "a \"b\"\n"); }

TEST_CASE("syntax errors name the place") {
    CHECK(ReadError("(sphere 0.1") == "test.slime:1: syntax error: '(' opened here is never closed");
    CHECK(ReadError("(a))") == "test.slime:1: syntax error: a stray ')'");
    CHECK(ReadError("\n(a]") == "test.slime:2: syntax error: ']' where ')' closes the list at line 2");
    CHECK(ReadError("\"abc") == "test.slime:1: syntax error: a string that is never closed");
    CHECK(ReadError("1.2.3") == "test.slime:1: syntax error: '1.2.3' is not a number");
    CHECK(ReadError("12abc") == "test.slime:1: syntax error: '12abc' is not a number");
    CHECK(ReadError(":") == "test.slime:1: syntax error: a ':' without a name");
}

TEST_CASE("printing reads back the same") {
    const char* text = "(paint \"dark-wood\" (box [1 0.006 1] :round 0) (sphere 0.5))";
    CHECK(Print(ReadOne(text)) == text);
    CHECK(PrintNumber(0.2 * -2) == "-0.4");
    CHECK(PrintNumber(3.0) == "3");
    CHECK(PrintNumber(0.1 + 0.2) == "0.3");
}

TEST_CASE("long lists break after their head") {
    Form f = ReadOne("(translate [0 0.5 0] (materialize \"wood\" (box [1 1 1] :round 0.01)) (materialize \"iron\" (box-frame [1.01 1.01 1.01] 0.04)))");
    CHECK(Print(f, 60) ==
          "(translate [0 0.5 0]\n"
          "  (materialize \"wood\" (box [1 1 1] :round 0.01))\n"
          "  (materialize \"iron\" (box-frame [1.01 1.01 1.01] 0.04)))");
}

TEST_CASE("short prints cut at a space") {
    Form f = ReadOne("(cylinder 0.1 0.5 :round 0.01 :from [0 0 0] :to [0 1 0])");
    CHECK(PrintShort(f, 24) == "(cylinder 0.1 0.5 :round ...)");
}
