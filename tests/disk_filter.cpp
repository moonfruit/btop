// SPDX-License-Identifier: Apache-2.0

#include "btop_disk_filter.hpp"

#include <gtest/gtest.h>

TEST(disk_filter, full_paths) {
	EXPECT_TRUE(Mem::matches_disk_filter({"/", "/mnt/*"}, "/"));
	EXPECT_TRUE(Mem::matches_disk_filter({"/", "/mnt/*"}, "/mnt/data"));
	EXPECT_FALSE(Mem::matches_disk_filter({"/", "/mnt/*"}, "/home"));
	EXPECT_FALSE(Mem::match_mountpoint("/home", "/home/user"));
	EXPECT_FALSE(Mem::match_mountpoint("home", "/home"));
	EXPECT_TRUE(Mem::match_mountpoint("/mnt/[a].*", "/mnt/[a].1"));
	EXPECT_FALSE(Mem::match_mountpoint("/mnt/[a].*", "/mnt/a.1"));
}

TEST(disk_filter, single_character) {
	EXPECT_TRUE(Mem::match_mountpoint("/disk?", "/disk1"));
	EXPECT_TRUE(Mem::match_mountpoint("/?盘", "/硬盘"));
	EXPECT_FALSE(Mem::match_mountpoint("/??", "/盘"));
	EXPECT_FALSE(Mem::match_mountpoint("/disk?", "/disk"));
	EXPECT_FALSE(Mem::match_mountpoint("/disk?", "/disk12"));
	EXPECT_FALSE(Mem::match_mountpoint("/mnt?data", "/mnt/data"));
}

TEST(disk_filter, single_level) {
	EXPECT_TRUE(Mem::match_mountpoint("/mnt/a*b", "/mnt/ab"));
	EXPECT_TRUE(Mem::match_mountpoint("/Volumes/*", "/Volumes/My Disk"));
	EXPECT_FALSE(Mem::match_mountpoint("/mnt/*", "/mnt/a/b"));
	EXPECT_FALSE(Mem::match_mountpoint("/mnt/*/data", "/mnt/data"));
}

TEST(disk_filter, recursive) {
	EXPECT_TRUE(Mem::match_mountpoint("**", "/"));
	EXPECT_TRUE(Mem::match_mountpoint("/mnt/**", "/mnt/a/b"));
	EXPECT_TRUE(Mem::match_mountpoint("/mnt/**/data", "/mnt/data"));
	EXPECT_TRUE(Mem::match_mountpoint("/mnt/**/data", "/mnt/a/b/data"));
	EXPECT_FALSE(Mem::match_mountpoint("/mnt/**/data", "/mnt/metadata"));
	EXPECT_TRUE(Mem::match_mountpoint("/**/d*/**/disk?", "/a/d1/b/d2/c/disk2"));
	EXPECT_FALSE(Mem::match_mountpoint("/**/d*/**/disk?", "/a/d1/b/d2/c/disk23"));
}
