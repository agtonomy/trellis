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

#include <google/protobuf/any.pb.h>
#include <google/protobuf/api.pb.h>
#include <gtest/gtest.h>

#include "trellis/core/test/test.pb.h"

// The JSON `trellis-cli topic echo` prints and a trellis-tui Watch shows, pinned so that the two
// cannot drift apart and neither can drift from what echo has always printed.

namespace trellis::tools {
namespace {

core::test::Test ATest() {
  core::test::Test message;
  message.set_id(7);
  message.set_msg("hi");
  return message;
}

}  // namespace

TEST(MessageJsonTest, WithoutWhitespaceItIsOneLine) {
  const absl::StatusOr<std::string> json = ToJson(ATest(), EchoOptions(/*add_whitespace=*/false));

  ASSERT_TRUE(json.ok()) << json.status();
  EXPECT_EQ(*json, R"({"id":7,"msg":"hi"})");
}

TEST(MessageJsonTest, WithWhitespaceItIsOneFieldToALine) {
  const absl::StatusOr<std::string> json = ToJson(ATest(), EchoOptions(/*add_whitespace=*/true));

  ASSERT_TRUE(json.ok()) << json.status();
  EXPECT_EQ(*json, "{\n \"id\": 7,\n \"msg\": \"hi\"\n}\n");
}

// Scalars, enums and repeated fields have no presence, so their defaults are printed; an unset
// message field has presence, and is not. An enum is its name.
TEST(MessageJsonTest, FieldsWithNoPresenceArePrintedAtTheirDefaults) {
  EXPECT_EQ(ToJson(core::test::Test{}, EchoOptions(false)).value(), R"({"id":0,"msg":""})");
  EXPECT_EQ(ToJson(core::test::TestFieldShapes{}, EchoOptions(false)).value(),
            R"({"ints":[],"tests":[],"kind":"KIND_UNSPECIFIED"})");
}

TEST(MessageJsonTest, FieldNamesAreLowerCamelCase) {
  google::protobuf::Method method;
  method.set_request_type_url("x");

  const absl::StatusOr<std::string> json = ToJson(method, EchoOptions(false));

  ASSERT_TRUE(json.ok()) << json.status();
  EXPECT_NE(json->find(R"("requestTypeUrl":"x")"), std::string::npos) << *json;
}

// An Any whose type is nowhere in the pool has no JSON form. Said, not thrown: whether to throw
// is the caller's to decide.
TEST(MessageJsonTest, AMessageWithNoJsonFormSaysWhy) {
  google::protobuf::Any unprintable;
  unprintable.set_type_url("type.googleapis.com/no.such.Type");

  const absl::StatusOr<std::string> json = ToJson(unprintable, EchoOptions(false));

  ASSERT_FALSE(json.ok());
  EXPECT_NE(json.status().message().find("google.protobuf.Any"), std::string::npos) << json.status();
}

}  // namespace trellis::tools
