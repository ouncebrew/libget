#ifndef UTILS_H
#define UTILS_H

#ifndef NETWORK_MOCK
#include <curl/curl.h>
#include <curl/easy.h>
#endif

#include <algorithm>
#include <cstdint>
#include <stdio.h>
#include <string>

// the struct to be passed in the write function.
typedef struct
{
	uint8_t* data;
	size_t data_size;
	uint64_t offset;
	FILE* out;
} ntwrk_struct_t;

// struct to hold download metadata for resume validation
typedef struct
{
	std::string etag;
	std::string last_modified;
	long content_length;
} download_metadata_t;

#define STATUS_DOWNLOADING 0
#define STATUS_INSTALLING 1
#define STATUS_REMOVING 2
#define STATUS_RELOADING 3
#define STATUS_UPDATING_STATUS 4
#define STATUS_ANALYZING 5

// folder stuff
bool mkpath(const std::string& path);
bool CreateSubfolder(std::string_view path);

// networking stuff
int init_networking();
int deinit_networking();
bool downloadFileToMemory(const std::string& path, std::string* buffer);				// writes to disk in BUF_SIZE chunks.
bool downloadFileToDisk(const std::string& remote_path, const std::string& local_path, bool resume = false); // saves file to local_path, optionally resuming
bool downloadFileToDiskWithMetadata(const std::string& remote_path, const std::string& local_path, bool resume, download_metadata_t* metadata);
bool getRemoteFileMetadata(const std::string& remote_path, download_metadata_t* metadata); // performs HEAD request to get metadata

#ifndef NETWORK_MOCK
void setPlatformCurlFlags(CURL* c);
void resetCurlToCleanState(CURL* c);  // reset curl handle to clean state after each use
#endif

// for cross platform dir creation
int my_mkdir(const std::string& path, int perms = 0700);
char* my_strptime(const char* s, const char* f, struct tm* tm);


// curl callback wrapper, progress is between 0 and 1 (inclusive)
typedef int (*libget_progress_callback_t)(void* clientp, double progress);

// callback for networking progress
// if set, will be invoked during the download
extern libget_progress_callback_t networking_callback;
extern int (*libget_status_callback)(int, int, int);
extern void* networking_callback_data; // User data to pass to networking_callback
extern std::string libget_platform; // selects the repo.json "variants" entry
void setUserAgent(const char* data);

// helper methods
const char* plural(int amount);
void cp(const char* from, const char* to);

// metadata helpers for resume validation
bool saveDownloadMetadata(const std::string& filepath, const download_metadata_t& metadata);
bool loadDownloadMetadata(const std::string& filepath, download_metadata_t* metadata);
std::string getMetadataPath(const std::string& filepath);

template <typename CharT>
inline std::basic_string<CharT> toLower(const std::basic_string<CharT>& str)
{
	std::basic_string<CharT> lower;
	std::transform(str.begin(), str.end(), std::back_inserter(lower), ::tolower);
	return lower;
}

int remove_empty_dirs(const char* name, int count);
bool libget_reset_data(const char* path);

std::string dir_name(const std::string& file_path);
bool compareLen(const std::string& a, const std::string& b);
bool is_dir(std::string_view path, struct dirent* ent);
std::string getHumanReadableBytes(uint64_t bytes);
// CA bundle override: sdmc:/kaihen/lib/{cacert.pem,ca-bundle.crt,curl-ca-bundle.crt}
// if present, else the embedded bundle.
std::string tlsCaBundlePath();
bool versionSatisfies(const std::string& version, const std::string& constraint);
// Parse "x[.x[.x[.x]]]" (optional leading 'v', trailing suffix ignored).
// Fills outSegments (zero-padded to 4) and outCount (1-4). Returns false if invalid.
bool parseNumericVersion(const std::string& in, int outSegments[4], int& outCount);
// Ordinal comparison: >0 if a is newer, 0 if equal, <0 if a is older.
// Non-numeric versions compare by exact string equality (equal, else a is "newer").
int compareVersions(const std::string& a, const std::string& b);
// Numeric equality with zero-padding ("1.0" == "1.0.0"); falls back to
// exact string match when either side isn't a numeric version.
bool versionsEqual(const std::string& a, const std::string& b);
#endif
