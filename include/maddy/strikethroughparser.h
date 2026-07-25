/*
 * This project is licensed under the MIT license. For more information see the
 * LICENSE file.
 */
#pragma once

// -----------------------------------------------------------------------------

#include <regex>
#include <string>

#include "maddy/lineparser.h"

// -----------------------------------------------------------------------------

namespace maddy {

// -----------------------------------------------------------------------------

/**
 * StrikeThroughParser
 *
 * @class
 */
class StrikeThroughParser : public LineParser
{
public:
  /**
   * Parse
   *
   * From Markdown: `text ~~text~~`
   *
   * To HTML: `text <s>text</s>`
   *
   * @method
   * @param {std::string&} line The line to interpret
   * @return {void}
   */
  void Parse(std::string& line) override
  {
    // Cheap pre-check: the regex below can only ever match a line that
    // contains "~~". Skipping the expensive backtracking regex (nested
    // negative lookaheads) for the common case of no "~~" avoids a full-line
    // regex scan without changing the result.
    if (line.find("~~") == std::string::npos)
    {
      return;
    }

    static std::regex re(
      R"((?!.*`.*|.*<code>.*)\~\~(?!.*`.*|.*<\/code>.*)([^\~]*)\~\~(?!.*`.*|.*<\/code>.*))"
    );
    static std::string replacement = "<s>$1</s>";

    line = std::regex_replace(line, re, replacement);
  }
}; // class StrikeThroughParser

// -----------------------------------------------------------------------------

} // namespace maddy
