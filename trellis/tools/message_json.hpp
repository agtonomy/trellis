/*
 * Copyright (C) 2025 Agtonomy
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef TRELLIS_TOOLS_MESSAGE_JSON_HPP_
#define TRELLIS_TOOLS_MESSAGE_JSON_HPP_

#include <google/protobuf/message.h>
#include <google/protobuf/util/json_util.h>

#include <string>

#include "absl/status/statusor.h"

namespace trellis::tools {

/// @p message printed with @p options, or why it could not be.
absl::StatusOr<std::string> ToJson(const google::protobuf::Message& message,
                                   const google::protobuf::util::JsonPrintOptions& options);

/**
 * @brief The options `trellis-cli topic echo` prints with.
 *
 * Shared by echo and a trellis-tui Watch, so the two read the same and stay that way. Depends
 * on protobuf alone, so the TUI can hold it without linking the middleware.
 *
 * @param add_whitespace One field to a line, as `topic echo --whitespace` prints it.
 */
google::protobuf::util::JsonPrintOptions EchoOptions(bool add_whitespace);

}  // namespace trellis::tools

#endif  // TRELLIS_TOOLS_MESSAGE_JSON_HPP_
