#pragma once
#include <juce_core/juce_core.h>
#include <vector>
#include <variant>
#include <optional>

namespace valoric::ir {

/**
 * Valoric IR — the canonical document model.
 *
 * One spelling, every projection. These mirror the Haxe authority
 * (kernel/ir/Ir.hx) and the TypeScript seam (ts/ir.ts) exactly.
 *
 * Reference: ~/Desktop/valoric/kernel/ir/Ir.hx
 * Reference: ~/Desktop/valoric-typescript/ts/ir.ts
 */

enum class Dir { h, v };

enum class SpaceRank {
    micro, withinGroup, groupPad, betweenGroups, betweenSections, page
};

enum class TyKind { Int, Str, Bool, List, Rec };

struct Ty {
    TyKind kind;

    static Ty ints() { return Ty{TyKind::Int}; }
    static Ty strs() { return Ty{TyKind::Str}; }
    static Ty bools() { return Ty{TyKind::Bool}; }
};

struct Val {
    enum class Kind { Int, Str, Bool };
    Kind kind;
    int64_t int_val{0};
    juce::String str_val{};
    bool bool_val{false};

    static Val ofInt(int64_t v) { return Val{Kind::Int, v}; }
    static Val ofStr(const juce::String& s) { return Val{Kind::Str, 0, s}; }
    static Val ofBool(bool b) { return Val{Kind::Bool, 0, {}, b}; }
};

struct Cell {
    juce::String id;
    Ty ty;
    std::optional<Val> init{};
    bool has_from{false};
};

struct Action {
    juce::String kind; // "set", "incr", "toggle", "append", "drop", "patch", "move"
    juce::String cell;
    std::optional<Val> to{};
};

struct Node {
    juce::String id;
    juce::String kind; // "stack", "text", "button", "input", "each", "img", "grid", "screen"
    juce::String content{};
    juce::String label{};
    std::optional<Action> act{};
    juce::String cell{}; // for input: the bound cell
    juce::String placeholder{};
    juce::String src{}; // for img: src, for each: list cell
    juce::String alt{};
    Dir dir{Dir::v};
    SpaceRank gap{SpaceRank::micro};
    juce::String cols{};
    std::vector<Node> kids{};
    juce::String at{}; // for screen: the cell that names it
};

struct Edge {
    juce::String src;
    juce::String fn;
    juce::String dst;
    juce::String slot;
};

struct IrApp {
    int v{0};
    std::vector<Cell> cells;
    std::vector<Edge> edges;
    Node root;
};

/** Parse a Valoric IR document from JSON. */
std::optional<IrApp> parseIr(const juce::String& json);

/** Serialize a Valoric IR document to JSON. */
juce::String serializeIr(const IrApp& app);

/** Create a sample counter app for testing/demo. */
IrApp makeSampleCounter();

/** Create a sample landing page for testing/demo. */
IrApp makeSampleLanding();

} // namespace valoric::ir
