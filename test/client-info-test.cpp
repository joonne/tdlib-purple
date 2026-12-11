#include "client-info.h"
#include <gtest/gtest.h>

TEST(ClientInfo, SystemVersionNamesTheSystemAndItsVersion)
{
    EXPECT_EQ("Sailfish OS 5.2.0.22",
              systemVersion("NAME=\"Sailfish OS\"\n"
                            "VERSION=\"5.2.0.22 (Finlayson)\"\n"
                            "VERSION_ID=5.2.0.22\n"
                            "PRETTY_NAME=\"Sailfish OS 5.2.0.22 (Finlayson)\"\n"));
}

TEST(ClientInfo, SystemVersionOfARollingSystemIsItsName)
{
    EXPECT_EQ("Arch Linux", systemVersion("NAME=\"Arch Linux\"\nPRETTY_NAME=\"Arch Linux\"\nID=arch\n"));
}

TEST(ClientInfo, SystemVersionWithoutOsReleaseIsUnknown)
{
    EXPECT_EQ("Unknown", systemVersion(""));
}

TEST(ClientInfo, DeviceModelOfASailfishPhoneIsItsName)
{
    EXPECT_EQ("Sony Xperia 10 III",
              deviceModel("NAME=\"Sony Xperia 10 III\"\nID=xqbt52\nVERSION_ID=1.0.1.25\n", "",
                          std::string("Sony Mobile Communications. PDX213(LAGOON v1)\0", 47)));
}

TEST(ClientInfo, DeviceModelOfAPcIsItsProductName)
{
    EXPECT_EQ("ThinkPad X1 Carbon Gen 9", deviceModel("", "ThinkPad X1 Carbon Gen 9\n", ""));
}

TEST(ClientInfo, DeviceModelOfAnArmBoardIsItsDeviceTreeModel)
{
    EXPECT_EQ("Raspberry Pi 4 Model B Rev 1.4",
              deviceModel("", "", std::string("Raspberry Pi 4 Model B Rev 1.4\0", 31)));
}

TEST(ClientInfo, DeviceModelWithNothingToReadIsDesktop)
{
    EXPECT_EQ("Desktop", deviceModel("", "", ""));
}
