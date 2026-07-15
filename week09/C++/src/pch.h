// pch.h: 这是预编译标头文件。
// 下方列出的文件仅编译一次，提高了将来生成的生成性能。
// 这还将影响 IntelliSense 性能，包括代码完成和许多代码浏览功能。
// 但是，如果此处列出的文件中的任何一个在生成之间有更新，它们全部都将被重新编译。
// 请勿在此处添加要频繁更新的文件，这将使得性能优势无效。

#ifndef PCH_H
#define PCH_H

// 添加要在此处预编译的标头
#include "framework.h"

// MSWORD.OLB
#import "libid:AC0714F2-3D04-11D1-AE7D-00A0C90F26F4" \
auto_rename auto_search raw_interfaces_only rename_namespace("AddinDesign")

// MSO.dll
#import "libid:2DF8D04C-5BFA-101B-BDE5-00AA0044DE52" \
    auto_rename auto_search raw_interfaces_only rename_namespace("Office")

// MSWORD.OLB
#import "libid:00020905-0000-0000-C000-000000000046" \
    rename_namespace("Word") \
    auto_rename auto_search raw_interfaces_only

// EXCEL.EXE
#import "libid:00020813-0000-0000-C000-000000000046" \
    rename_namespace("Excel") \
    auto_rename auto_search

// MSPPT.OLB
#import "libid:91493440-5A91-11CF-8700-00AA0060263B" \
    rename_namespace("PowerPoint") \
    auto_rename auto_search raw_interfaces_only

using namespace AddinDesign;
using namespace Office;

#endif //PCH_H