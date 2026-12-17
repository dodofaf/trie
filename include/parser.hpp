#pragma once

#include "token.hpp"
#include "command.hpp"

#include <optional>
#include <vector>

std::optional<Command> parse(const std::vector<Token>& tokens);

