#import <Cocoa/Cocoa.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include "FileDialog.h"

namespace {
    void applyInitialDirectory(NSSavePanel* panel, const std::filesystem::path& initialDir) {
        if (!initialDir.empty() && std::filesystem::exists(initialDir)) {
            // If a file path was passed instead of a folder, use its parent directory
            std::filesystem::path dir = std::filesystem::is_directory(initialDir)
                                        ? initialDir
                                        : initialDir.parent_path();

            NSString* nsPath = [NSString stringWithUTF8String:dir.c_str()];
            NSURL* dirURL = [NSURL fileURLWithPath:nsPath isDirectory:YES];
            [panel setDirectoryURL:dirURL];
        }
    }

    void applyFileFilters(NSSavePanel* panel, const std::vector<std::string>& extensions, NSString* promptPrefix) {
        if (extensions.empty()) return;

        NSMutableArray<NSString*>* displayExts = [NSMutableArray array];
        for (const auto& ext : extensions) {
            [displayExts addObject:[NSString stringWithFormat:@".%s", ext.c_str()]];
        }
        [panel setMessage:[NSString stringWithFormat:@"%@ (%@)",
                           promptPrefix, [displayExts componentsJoinedByString:@", "]]];

        if (@available(macOS 11.0, *)) {
            NSMutableArray<UTType*>* contentTypes = [NSMutableArray array];
            for (const auto& ext : extensions) {
                NSString* nsExt = [NSString stringWithUTF8String:ext.c_str()];
                UTType* type = [UTType typeWithFilenameExtension:nsExt];
                if (type) {
                    [contentTypes addObject:type];
                }
            }
            [panel setAllowedContentTypes:contentTypes];
        }
    }
}

std::filesystem::path openMacFileDialog(const std::vector<std::string>& extensions,
                                        const std::filesystem::path& initialDir) {
    @autoreleasepool {
        NSOpenPanel* panel = [NSOpenPanel openPanel];
        [panel setCanChooseFiles:YES];
        [panel setCanChooseDirectories:NO];
        [panel setAllowsMultipleSelection:NO];

        applyInitialDirectory(panel, initialDir);
        applyFileFilters(panel, extensions, @"Select a file");

        if ([panel runModal] == NSModalResponseOK) {
            NSURL* selectedFile = [[panel URLs] objectAtIndex:0];
            return std::filesystem::path([[selectedFile path] UTF8String]);
        }
    }
    return {}; // Empty path if canceled
}

std::filesystem::path saveMacFileDialog(const std::string& defaultName,
                                        const std::vector<std::string>& extensions,
                                        const std::filesystem::path& initialDir) {
    @autoreleasepool {
        NSSavePanel* panel = [NSSavePanel savePanel];
        [panel setCanCreateDirectories:YES];

        if (!defaultName.empty()) {
            [panel setNameFieldStringValue:[NSString stringWithUTF8String:defaultName.c_str()]];
        }

        applyInitialDirectory(panel, initialDir);
        applyFileFilters(panel, extensions, @"Save file as");

        if ([panel runModal] == NSModalResponseOK) {
            NSURL* targetFile = [panel URL];
            if (targetFile) {
                return std::filesystem::path([[targetFile path] UTF8String]);
            }
        }
    }
    return {}; // Empty path if canceled
}
