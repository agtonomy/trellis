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

#include "trellis/tools/message_json.hpp"

#include <fmt/format.h>

namespace trellis::tools {

absl::StatusOr<std::string> ToJson(const google::protobuf::Message& message,
                                   const google::protobuf::util::JsonPrintOptions& options) {
  std::string json;
  const auto status = google::protobuf::util::MessageToJsonString(message, &json, options);
  if (!status.ok()) {
    return absl::Status(status.code(), fmt::format("Could not print message type {} as JSON (status = {})",
                                                   message.GetDescriptor()->full_name(), status.message()));
  }
  return json;
}

google::protobuf::util::JsonPrintOptions EchoOptions(bool add_whitespace) {
  google::protobuf::util::JsonPrintOptions options;
  options.add_whitespace = add_whitespace;
  options.always_print_fields_with_no_presence = true;
  options.always_print_enums_as_ints = false;
  options.preserve_proto_field_names = false;
  return options;
}

}  // namespace trellis::tools
