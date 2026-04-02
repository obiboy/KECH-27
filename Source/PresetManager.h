#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

class PresetManager
{
public:
    // Processor class ID from moduleinfo.json (Audio Module Class CID)
    static constexpr const char* processorClassID = "ABCDEF019182FAEB4D616E754B483237";
    static_assert(sizeof("ABCDEF019182FAEB4D616E754B483237") - 1 == 32,
                  "processorClassID must be exactly 32 characters");

    PresetManager(juce::AudioProcessor& proc)
        : processor(proc)
    {
        juce::PropertiesFile::Options options;
        options.applicationName     = "KECH-27";
        options.filenameSuffix      = "settings";
        options.osxLibrarySubFolder = "Application Support";
        properties = std::make_unique<juce::PropertiesFile>(options);

        juce::String savedPath = properties->getValue("presetDirectory", "");

        if (savedPath.isNotEmpty() && juce::File(savedPath).isDirectory())
            rootDir = juce::File(savedPath);
        else
            rootDir = juce::File::getSpecialLocation(
                      juce::File::userDocumentsDirectory)
                  .getChildFile("KECH-27")
                  .getChildFile("Presets");

        if (!rootDir.exists())
            rootDir.createDirectory();

        loadFolderList();

        // Auto-select Default folder on startup
        selectFolder(0);
    }

    // ---- Directory management ----
    void setRootDirectory(const juce::File& newDir)
    {
        rootDir = newDir;
        if (!rootDir.exists())
            rootDir.createDirectory();
        properties->setValue("presetDirectory", newDir.getFullPathName());
        properties->saveIfNeeded();
        loadFolderList();
        currentFolderIndex = -1;
        presetNames.clear();
        presetFiles.clear();
    }

    juce::File getRootDirectory() const { return rootDir; }

    // ---- Folder list ----
    void loadFolderList()
    {
        folderNames.clear();
        folderFiles.clear();

        // Add root as first entry
        folderNames.add("Defaults");
        folderFiles.add(rootDir);

        // Add subfolders
        auto dirs = rootDir.findChildFiles(
                        juce::File::findDirectories, false);
        dirs.sort();
        for (auto& d : dirs)
        {
            folderNames.add(d.getFileName());
            folderFiles.add(d);
        }
    }

    // ---- Select folder — loads preset list for that folder ----
    void selectFolder(int index)
    {
        if (index < 0 || index >= folderFiles.size()) return;
        currentFolderIndex = index;
        loadPresetList(folderFiles[index]);
    }

    // ---- Preset list for selected folder ----
    void loadPresetList(const juce::File& folder)
    {
        presetNames.clear();
        presetFiles.clear();

        auto files = folder.findChildFiles(
                         juce::File::findFiles, false, "*.vstpreset");
        files.sort();

        for (auto& f : files)
        {
            presetNames.add(f.getFileNameWithoutExtension());
            presetFiles.add(f);
        }
        currentPresetIndex = -1;
    }

    // ---- Save ----
    void savePreset(const juce::String& name,
                    const juce::String& subfolder = "")
    {
        juce::File targetDir = subfolder.isEmpty()
                             ? rootDir
                             : rootDir.getChildFile(subfolder);

        if (!targetDir.exists())
            targetDir.createDirectory();

        // Capture plugin state
        juce::MemoryBlock stateData;
        processor.getStateInformation(stateData);

        const int64_t stateSize   = (int64_t) stateData.getSize();
        const int64_t stateOffset = 48;               // immediately after header
        const int64_t listOffset  = stateOffset + stateSize;

        juce::MemoryOutputStream out;

        // ---- VST3 preset header (48 bytes) ----
        out.write("VST3", 4);
        writeInt32LE(out, 1);                         // version
        out.write(processorClassID, 32);              // processor class ID (no null terminator)
        writeInt64LE(out, listOffset);                // offset to chunk list

        // ---- Component state ----
        out.write(stateData.getData(), (size_t) stateSize);

        // ---- Chunk list ----
        out.write("List", 4);
        writeInt32LE(out, 1);                         // one chunk entry
        out.write("Comp", 4);                         // component state chunk
        writeInt64LE(out, stateOffset);               // byte offset to state data
        writeInt64LE(out, stateSize);                 // byte size of state data

        juce::File presetFile = targetDir.getChildFile(name + ".vstpreset");
        presetFile.replaceWithData(out.getData(), out.getDataSize());

        if (subfolder.isNotEmpty())
            loadFolderList();
        loadPresetList(targetDir);

        for (int i = 0; i < presetFiles.size(); ++i)
            if (presetFiles[i] == presetFile)
                currentPresetIndex = i;
    }

    // ---- Load ----
    void loadPreset(int index)
    {
        if (index < 0 || index >= presetFiles.size()) return;

        juce::File f = presetFiles[index];
        if (!f.exists()) return;

        juce::MemoryBlock fileData;
        if (!f.loadFileAsData(fileData)) return;

        const auto* data = static_cast<const uint8_t*>(fileData.getData());
        const size_t size = fileData.getSize();

        // Validate magic "VST3"
        if (size < 48 || memcmp(data, "VST3", 4) != 0) return;

        // Read listOffset (int64 LE at byte 40)
        int64_t listOffset = 0;
        memcpy(&listOffset, data + 40, 8);
        listOffset = juce::ByteOrder::swapIfBigEndian(listOffset);

        if (listOffset < 48 || (size_t) listOffset + 8 > size) return;
        if (memcmp(data + listOffset, "List", 4) != 0) return;

        int32_t count = 0;
        memcpy(&count, data + listOffset + 4, 4);
        count = juce::ByteOrder::swapIfBigEndian(count);

        // Walk chunk list entries (each entry: 4-byte ID + 8-byte offset + 8-byte size = 20 bytes)
        int64_t compOffset = -1, compSize = -1;
        const uint8_t* entry = data + listOffset + 8;

        for (int32_t i = 0; i < count; ++i)
        {
            if ((size_t)(entry - data) + 20 > size) break;

            if (memcmp(entry, "Comp", 4) == 0)
            {
                memcpy(&compOffset, entry + 4, 8);
                memcpy(&compSize,   entry + 12, 8);
                compOffset = juce::ByteOrder::swapIfBigEndian(compOffset);
                compSize   = juce::ByteOrder::swapIfBigEndian(compSize);
                break;
            }
            entry += 20;
        }

        if (compOffset < 0 || compSize <= 0) return;
        if ((size_t)(compOffset + compSize) > size) return;

        processor.setStateInformation(data + compOffset, (int) compSize);
        currentPresetIndex = index;
    }

    void loadNext()
    {
        if (presetNames.isEmpty()) return;
        loadPreset((currentPresetIndex + 1) % presetNames.size());
    }

    void loadPrevious()
    {
        if (presetNames.isEmpty()) return;
        int idx = currentPresetIndex - 1;
        if (idx < 0) idx = presetNames.size() - 1;
        loadPreset(idx);
    }

    // ---- Getters ----
    const juce::StringArray& getFolderNames()  const { return folderNames; }
    const juce::StringArray& getPresetNames()  const { return presetNames; }
    int getCurrentFolderIndex()                const { return currentFolderIndex; }
    int getCurrentPresetIndex()                const { return currentPresetIndex; }

    juce::String getCurrentPresetName() const
    {
        if (currentPresetIndex >= 0
            && currentPresetIndex < presetNames.size())
            return presetNames[currentPresetIndex];
        return "Default";
    }

private:
    static void writeInt32LE(juce::MemoryOutputStream& out, int32_t val)
    {
        uint8_t b[4] = {
            (uint8_t) (val & 0xFF),
            (uint8_t) ((val >> 8)  & 0xFF),
            (uint8_t) ((val >> 16) & 0xFF),
            (uint8_t) ((val >> 24) & 0xFF)
        };
        out.write(b, 4);
    }

    static void writeInt64LE(juce::MemoryOutputStream& out, int64_t val)
    {
        uint8_t b[8] = {
            (uint8_t) (val & 0xFF),
            (uint8_t) ((val >> 8)  & 0xFF),
            (uint8_t) ((val >> 16) & 0xFF),
            (uint8_t) ((val >> 24) & 0xFF),
            (uint8_t) ((val >> 32) & 0xFF),
            (uint8_t) ((val >> 40) & 0xFF),
            (uint8_t) ((val >> 48) & 0xFF),
            (uint8_t) ((val >> 56) & 0xFF)
        };
        out.write(b, 8);
    }

    juce::AudioProcessor& processor;
    juce::File            rootDir;

    juce::StringArray        folderNames;
    juce::Array<juce::File>  folderFiles;
    int currentFolderIndex = -1;

    juce::StringArray        presetNames;
    juce::Array<juce::File>  presetFiles;
    int currentPresetIndex = -1;

    std::unique_ptr<juce::PropertiesFile> properties;
};
