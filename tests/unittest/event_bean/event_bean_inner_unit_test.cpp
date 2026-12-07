/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <gtest/gtest.h>
#include "event_bean.h"
#include "iremote_proxy.h"
#include "parcel.h"

using namespace std;
using namespace testing::ext;
using namespace OHOS::Media;

namespace OHOS {
namespace Media {
namespace EventBeanUT {
class EventBeanInnerUnitTest : public testing::Test {
public:
    static void SetUpTestCase(void);

    static void TearDownTestCase(void);

    void SetUp(void);

    void TearDown(void);

    std::shared_ptr<MediaMonitor::EventBean> eventBean_;
    const std::string strKey = "invalidKey";
    std::string strValue = "invalidValue";
    int32_t int32Value_ = -1;
    uint64_t uint64Value_ = -1;
    float floatValue_ = -1.0f;
    std::map<std::string, std::int32_t> int32Map_;
    std::map<std::string, std::string> stringMap_;
    std::map<std::string, uint64_t> uint64Map_;
    std::map<std::string, float> floatMap_;
};

void EventBeanInnerUnitTest::SetUpTestCase(void) {}

void EventBeanInnerUnitTest::TearDownTestCase(void) {}

void EventBeanInnerUnitTest::SetUp(void)
{
    eventBean_ = std::make_shared<MediaMonitor::EventBean>();
}

void EventBeanInnerUnitTest::TearDown(void)
{
    eventBean_ = nullptr;
}

/**
 * @tc.name: GetIntValue_001
 * @tc.desc: Test GetIntValue interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetIntValue_001, TestSize.Level1)
{
    EXPECT_EQ(-1, eventBean_->GetIntValue(strKey));
}

/**
 * @tc.name: GetStringValue_001
 * @tc.desc: Test GetStringValue interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetStringValue_001, TestSize.Level1)
{
    EXPECT_EQ("UNKNOWN", eventBean_->GetStringValue(strKey));
}

/**
 * @tc.name: GetUint64Value_001
 * @tc.desc: Test GetUint64Value interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetUint64Value_001, TestSize.Level1)
{
    EXPECT_EQ(0, eventBean_->GetUint64Value(strKey));
}

/**
 * @tc.name: GetFloatValue_001
 * @tc.desc: Test GetFloatValue interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetFloatValue_001, TestSize.Level1)
{
    EXPECT_EQ(0, eventBean_->GetFloatValue(strKey));
}

/**
 * @tc.name: UpdateIntMap_001
 * @tc.desc: Test UpdateIntMap interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, UpdateIntMap_001, TestSize.Level1)
{
    eventBean_->UpdateIntMap(strKey, 0);
    EXPECT_EQ(-1, eventBean_->GetIntValue(strKey));
}

/**
 * @tc.name: UpdateStringMap_001
 * @tc.desc: Test UpdateStringMap interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, UpdateStringMap_001, TestSize.Level1)
{
    eventBean_->UpdateStringMap(strKey, strValue);
    EXPECT_EQ("UNKNOWN", eventBean_->GetStringValue(strKey));
}

/**
 * @tc.name: UpdateUint64Map_001
 * @tc.desc: Test UpdateUint64Map interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, UpdateUint64Map_001, TestSize.Level1)
{
    eventBean_->UpdateUint64Map(strKey, 1);
    EXPECT_EQ(0, eventBean_->GetUint64Value(strKey));
}

/**
 * @tc.name: UpdateFloatMap_001
 * @tc.desc: Test UpdateFloatMap interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, UpdateFloatMap_001, TestSize.Level1)
{
    eventBean_->UpdateFloatMap(strKey, 1);
    EXPECT_EQ(0, eventBean_->GetFloatValue(strKey));
}

/**
 * @tc.name: GetIntMap_001
 * @tc.desc: Test GetIntMap interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetIntMap_001, TestSize.Level1)
{
    eventBean_->Add(strKey, int32Value_);
    int32Map_ = eventBean_->GetIntMap();
    EXPECT_EQ(int32Value_, int32Map_[strKey]);
    int32Map_.clear();
}

/**
 * @tc.name: GetStringMap_001
 * @tc.desc: Test GetStringMap interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetStringMap_001, TestSize.Level1)
{
    eventBean_->Add(strKey, strValue);
    stringMap_ = eventBean_->GetStringMap();
    EXPECT_EQ(strValue, stringMap_[strKey]);
    stringMap_.clear();
}

/**
 * @tc.name: GetUint64Map_001
 * @tc.desc: Test GetUint64Map interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetUint64Map_001, TestSize.Level1)
{
    eventBean_->Add(strKey, uint64Value_);
    uint64Map_ = eventBean_->GetUint64Map();
    EXPECT_EQ(uint64Value_, uint64Map_[strKey]);
    uint64Map_.clear();
}

/**
 * @tc.name: GetFloatMap_001
 * @tc.desc: Test GetFloatMap interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetFloatMap_001, TestSize.Level1)
{
    eventBean_->Add(strKey, floatValue_);
    floatMap_ = eventBean_->GetFloatMap();
    EXPECT_EQ(floatValue_, floatMap_[strKey]);
    floatMap_.clear();
}

/**
 * @tc.name: ReadFromParcel_001
 * @tc.desc: Test ReadFromParcel interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, ReadFromParcel_001, TestSize.Level1)
{
    MessageParcel parcel;
    eventBean_->ReadFromParcel(parcel);
    EXPECT_NE(nullptr, eventBean_);
}

/**
 * @tc.name: Unmarshalling_001
 * @tc.desc: Test Unmarshalling interface
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, Unmarshalling_001, TestSize.Level1)
{
    Parcel data;
    MediaMonitor::EventBean *eventBean = eventBean_->Unmarshalling(data);
    EXPECT_NE(nullptr, eventBean);
    delete eventBean;
}

/**
 * @tc.name: GetIntValue_002
 * @tc.desc: Test GetIntValue with an existing key
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetIntValue_002, TestSize.Level1)
{
    eventBean_->Add("intKey", 100);
    EXPECT_EQ(100, eventBean_->GetIntValue("intKey"));
}

/**
 * @tc.name: GetStringValue_002
 * @tc.desc: Test GetStringValue with an existing key
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetStringValue_002, TestSize.Level1)
{
    eventBean_->Add("stringKey", strValue);
    EXPECT_EQ(strValue, eventBean_->GetStringValue("stringKey"));
}

/**
 * @tc.name: GetUint64Value_002
 * @tc.desc: Test GetUint64Value with an existing key
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetUint64Value_002, TestSize.Level1)
{
    eventBean_->Add("uint64Key", static_cast<uint64_t>(8888));
    EXPECT_EQ(static_cast<uint64_t>(8888), eventBean_->GetUint64Value("uint64Key"));
}

/**
 * @tc.name: GetFloatValue_002
 * @tc.desc: Test GetFloatValue with an existing key
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, GetFloatValue_002, TestSize.Level1)
{
    eventBean_->Add("floatKey", 3.14f);
    EXPECT_FLOAT_EQ(3.14f, eventBean_->GetFloatValue("floatKey"));
}

/**
 * @tc.name: UpdateIntMap_002
 * @tc.desc: Test UpdateIntMap with an existing key updates the value
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, UpdateIntMap_002, TestSize.Level1)
{
    eventBean_->Add("intKey", 100);
    eventBean_->UpdateIntMap("intKey", 200);
    EXPECT_EQ(200, eventBean_->GetIntValue("intKey"));
}

/**
 * @tc.name: UpdateStringMap_002
 * @tc.desc: Test UpdateStringMap with an existing key updates the value
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, UpdateStringMap_002, TestSize.Level1)
{
    eventBean_->Add("stringKey", strValue);
    eventBean_->UpdateStringMap("stringKey", "updatedValue");
    EXPECT_EQ("updatedValue", eventBean_->GetStringValue("stringKey"));
}

/**
 * @tc.name: UpdateUint64Map_002
 * @tc.desc: Test UpdateUint64Map with an existing key updates the value
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, UpdateUint64Map_002, TestSize.Level1)
{
    eventBean_->Add("uint64Key", static_cast<uint64_t>(8888));
    eventBean_->UpdateUint64Map("uint64Key", static_cast<uint64_t>(9999));
    EXPECT_EQ(static_cast<uint64_t>(9999), eventBean_->GetUint64Value("uint64Key"));
}

/**
 * @tc.name: UpdateFloatMap_002
 * @tc.desc: Test UpdateFloatMap with an existing key updates the value
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, UpdateFloatMap_002, TestSize.Level1)
{
    eventBean_->Add("floatKey", 3.14f);
    eventBean_->UpdateFloatMap("floatKey", 6.28f);
    EXPECT_FLOAT_EQ(6.28f, eventBean_->GetFloatValue("floatKey"));
}

/**
 * @tc.name: SetModuleId_001
 * @tc.desc: Test SetModuleId/SetEventId/SetEventType and the corresponding getters
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, SetModuleId_001, TestSize.Level1)
{
    MediaMonitor::ModuleId moduleId = MediaMonitor::ModuleId::AUDIO;
    MediaMonitor::EventId eventId = MediaMonitor::EventId::DEVICE_CHANGE;
    MediaMonitor::EventType eventType = MediaMonitor::EventType::BEHAVIOR_EVENT;
    eventBean_->SetModuleId(moduleId);
    eventBean_->SetEventId(eventId);
    eventBean_->SetEventType(eventType);
    EXPECT_EQ(moduleId, eventBean_->GetModuleId());
    EXPECT_EQ(eventId, eventBean_->GetEventId());
    EXPECT_EQ(eventType, eventBean_->GetEventType());
}

/**
 * @tc.name: Marshalling_001
 * @tc.desc: Test Marshalling with all four map types populated and Unmarshalling restores
 *           module/event ids, event type and all map values (round trip)
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, Marshalling_001, TestSize.Level1)
{
    MediaMonitor::EventBean eventBean(MediaMonitor::ModuleId::AUDIO,
        MediaMonitor::EventId::DEVICE_CHANGE, MediaMonitor::EventType::BEHAVIOR_EVENT);
    eventBean.Add("intKey", 100);
    eventBean.Add("stringKey", strValue);
    eventBean.Add("uint64Key", static_cast<uint64_t>(8888));
    eventBean.Add("floatKey", 3.14f);

    MessageParcel parcel;
    EXPECT_TRUE(eventBean.Marshalling(parcel));

    MediaMonitor::EventBean *destBean = MediaMonitor::EventBean::Unmarshalling(parcel);
    ASSERT_NE(nullptr, destBean);
    EXPECT_EQ(MediaMonitor::ModuleId::AUDIO, destBean->GetModuleId());
    EXPECT_EQ(MediaMonitor::EventId::DEVICE_CHANGE, destBean->GetEventId());
    EXPECT_EQ(MediaMonitor::EventType::BEHAVIOR_EVENT, destBean->GetEventType());
    EXPECT_EQ(100, destBean->GetIntValue("intKey"));
    EXPECT_EQ(strValue, destBean->GetStringValue("stringKey"));
    EXPECT_EQ(static_cast<uint64_t>(8888), destBean->GetUint64Value("uint64Key"));
    EXPECT_FLOAT_EQ(3.14f, destBean->GetFloatValue("floatKey"));
    EXPECT_EQ(1U, destBean->GetIntMap().size());
    EXPECT_EQ(1U, destBean->GetStringMap().size());
    EXPECT_EQ(1U, destBean->GetUint64Map().size());
    EXPECT_EQ(1U, destBean->GetFloatMap().size());
    delete destBean;
}

/**
 * @tc.name: Marshalling_002
 * @tc.desc: Test Marshalling returns false when any map size reaches the maximum
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, Marshalling_002, TestSize.Level1)
{
    constexpr int32_t maxEventBeanMapSize = 200; // keep in sync with MAX_MAP_SIZE in event_bean.cpp

    MediaMonitor::EventBean intBean;
    for (int32_t index = 0; index < maxEventBeanMapSize; ++index) {
        intBean.Add("intKey" + std::to_string(index), index);
    }
    MessageParcel intParcel;
    EXPECT_FALSE(intBean.Marshalling(intParcel));

    MediaMonitor::EventBean stringBean;
    for (int32_t index = 0; index < maxEventBeanMapSize; ++index) {
        stringBean.Add("stringKey" + std::to_string(index), strValue);
    }
    MessageParcel stringParcel;
    EXPECT_FALSE(stringBean.Marshalling(stringParcel));

    MediaMonitor::EventBean uint64Bean;
    for (int32_t index = 0; index < maxEventBeanMapSize; ++index) {
        uint64Bean.Add("uint64Key" + std::to_string(index), static_cast<uint64_t>(index));
    }
    MessageParcel uint64Parcel;
    EXPECT_FALSE(uint64Bean.Marshalling(uint64Parcel));

    MediaMonitor::EventBean floatBean;
    for (int32_t index = 0; index < maxEventBeanMapSize; ++index) {
        floatBean.Add("floatKey" + std::to_string(index), static_cast<float>(index));
    }
    MessageParcel floatParcel;
    EXPECT_FALSE(floatBean.Marshalling(floatParcel));
}

/**
 * @tc.name: ReadFromParcel_002
 * @tc.desc: Test ReadFromParcel returns early without filling maps when any map size
 *           read from the parcel reaches the maximum
 * @tc.type: FUNC
 */
HWTEST_F(EventBeanInnerUnitTest, ReadFromParcel_002, TestSize.Level1)
{
    constexpr int32_t oversizedMapSize = 200; // keep in sync with MAX_MAP_SIZE in event_bean.cpp

    MessageParcel intParcel;
    intParcel.WriteInt32(0); // moduleId
    intParcel.WriteInt32(0); // eventId
    intParcel.WriteInt32(0); // eventType
    intParcel.WriteInt32(oversizedMapSize);
    eventBean_->ReadFromParcel(intParcel);
    EXPECT_TRUE(eventBean_->GetIntMap().empty());

    MessageParcel stringParcel;
    stringParcel.WriteInt32(0); // moduleId
    stringParcel.WriteInt32(0); // eventId
    stringParcel.WriteInt32(0); // eventType
    stringParcel.WriteInt32(0); // intMapSize
    stringParcel.WriteInt32(oversizedMapSize);
    eventBean_->ReadFromParcel(stringParcel);
    EXPECT_TRUE(eventBean_->GetStringMap().empty());

    MessageParcel uint64Parcel;
    uint64Parcel.WriteInt32(0); // moduleId
    uint64Parcel.WriteInt32(0); // eventId
    uint64Parcel.WriteInt32(0); // eventType
    uint64Parcel.WriteInt32(0); // intMapSize
    uint64Parcel.WriteInt32(0); // stringMapSize
    uint64Parcel.WriteInt32(oversizedMapSize);
    eventBean_->ReadFromParcel(uint64Parcel);
    EXPECT_TRUE(eventBean_->GetUint64Map().empty());

    MessageParcel floatParcel;
    floatParcel.WriteInt32(0); // moduleId
    floatParcel.WriteInt32(0); // eventId
    floatParcel.WriteInt32(0); // eventType
    floatParcel.WriteInt32(0); // intMapSize
    floatParcel.WriteInt32(0); // stringMapSize
    floatParcel.WriteInt32(0); // uint64MapSize
    floatParcel.WriteInt32(oversizedMapSize);
    eventBean_->ReadFromParcel(floatParcel);
    EXPECT_TRUE(eventBean_->GetFloatMap().empty());
}

} // namespace EventBeanUT
} // namespace Media
} // namespace OHOS
