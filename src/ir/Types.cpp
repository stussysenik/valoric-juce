#include "Types.h"

namespace valoric::ir {

std::optional<IrApp> parseIr(const juce::String& /*json*/) {
    // TODO: JSON parsing
    return std::nullopt;
}

juce::String serializeIr(const IrApp& /*app*/) {
    // TODO: JSON serialization
    return juce::String{};
}

IrApp makeSampleCounter() {
    IrApp app;
    app.v = 0;

    // cells
    app.cells.push_back(Cell{"count", Ty::ints(), Val::ofInt(0)});

    // root: vertical stack
    Node root;
    root.id = "root";
    root.kind = "stack";
    root.dir = Dir::v;
    root.gap = SpaceRank::groupPad;

    // title text
    Node title;
    title.id = "title";
    title.kind = "text";
    title.content = "Counter";
    root.kids.push_back(title);

    // count text
    Node countText;
    countText.id = "countText";
    countText.kind = "text";
    countText.content = "0";
    root.kids.push_back(countText);

    // increment button
    Node incrBtn;
    incrBtn.id = "incrBtn";
    incrBtn.kind = "button";
    incrBtn.label = "+1";
    incrBtn.act = Action{"incr", "count"};
    root.kids.push_back(incrBtn);

    // decrement button
    Node decrBtn;
    decrBtn.id = "decrBtn";
    decrBtn.kind = "button";
    decrBtn.label = "-1";
    decrBtn.act = Action{"set", "count", Val::ofInt(0)}; // simplified
    root.kids.push_back(decrBtn);

    app.root = root;
    return app;
}

IrApp makeSampleLanding() {
    IrApp app;
    app.v = 0;

    // cells
    app.cells.push_back(Cell{"email", Ty::strs(), Val::ofStr("")});
    app.cells.push_back(Cell{"subscribed", Ty::bools(), Val::ofBool(false)});

    // root: vertical stack
    Node root;
    root.id = "root";
    root.kind = "stack";
    root.dir = Dir::v;
    root.gap = SpaceRank::betweenSections;

    // hero section
    Node hero;
    hero.id = "hero";
    hero.kind = "stack";
    hero.dir = Dir::v;
    hero.gap = SpaceRank::groupPad;

    Node headline;
    headline.id = "headline";
    headline.kind = "text";
    headline.content = "Valoric — Websites with Sound";
    hero.kids.push_back(headline);

    Node sub;
    sub.id = "sub";
    sub.kind = "text";
    sub.content = "Full-stack website generator with audio components";
    hero.kids.push_back(sub);

    // CTA button
    Node cta;
    cta.id = "cta";
    cta.kind = "button";
    cta.label = "Get Started";
    hero.kids.push_back(cta);

    root.kids.push_back(hero);

    // features grid
    Node features;
    features.id = "features";
    features.kind = "grid";
    features.cols = "3";
    features.gap = SpaceRank::groupPad;

    // feature 1
    Node f1;
    f1.id = "f1";
    f1.kind = "stack";
    f1.dir = Dir::v;
    Node f1t;
    f1t.id = "f1t";
    f1t.kind = "text";
    f1t.content = "Visual Builder";
    f1.kids.push_back(f1t);
    Node f1d;
    f1d.id = "f1d";
    f1d.kind = "text";
    f1d.content = "Design with a node-graph canvas";
    f1.kids.push_back(f1d);
    features.kids.push_back(f1);

    // feature 2
    Node f2;
    f2.id = "f2";
    f2.kind = "stack";
    f2.dir = Dir::v;
    Node f2t;
    f2t.id = "f2t";
    f2t.kind = "text";
    f2t.content = "Sound Engine";
    f2.kids.push_back(f2t);
    Node f2d;
    f2d.id = "f2d";
    f2d.kind = "text";
    f2d.content = "Built-in audio synthesis";
    f2.kids.push_back(f2d);
    features.kids.push_back(f2);

    // feature 3
    Node f3;
    f3.id = "f3";
    f3.kind = "stack";
    f3.dir = Dir::v;
    Node f3t;
    f3t.id = "f3t";
    f3t.kind = "text";
    f3t.content = "One-Click Deploy";
    f3.kids.push_back(f3t);
    Node f3d;
    f3d.id = "f3d";
    f3d.kind = "text";
    f3d.content = "Managed SaaS hosting";
    f3.kids.push_back(f3d);
    features.kids.push_back(f3);

    root.kids.push_back(features);

    // email signup
    Node signup;
    signup.id = "signup";
    signup.kind = "stack";
    signup.dir = Dir::h;
    signup.gap = SpaceRank::micro;

    Node emailInput;
    emailInput.id = "emailInput";
    emailInput.kind = "input";
    emailInput.cell = "email";
    emailInput.placeholder = "you@company.com";
    signup.kids.push_back(emailInput);

    Node signupBtn;
    signupBtn.id = "signupBtn";
    signupBtn.kind = "button";
    signupBtn.label = "Subscribe";
    signupBtn.act = Action{"set", "subscribed", Val::ofBool(true)};
    signup.kids.push_back(signupBtn);

    root.kids.push_back(signup);

    app.root = root;
    return app;
}

} // namespace valoric::ir
