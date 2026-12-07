#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <list>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <regex>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <unistd.h>
#include <Eigen/Dense>
#include <png++/png.hpp>
#include <openssl/md5.h>

using namespace std;

typedef Eigen::Vector3d vec3;
typedef Eigen::Matrix3d mat3;
typedef Eigen::Vector2i vec;
typedef Eigen::Vector3i v3;

static unordered_map<string, int> names;

int remap(string name) {
    auto it = names.find(name);
    if (it != names.end())
        return it->second;
    int id = names.size();
    names[name] = id;
    return id;
}

struct Hash {
    size_t operator ()(const pair<int, int>& k) const {
        return ((uint64_t)k.first << 32) + k.second;
    }
};

struct VHash {
    size_t operator ()(const vec& k) const {
        return ((uint64_t)k[1] << 32) + ((uint64_t)k[0] & 0xFFFFFFFFllu);
    }
};

struct V3Hash {
    size_t operator ()(const v3& k) const {
        return (((uint64_t)k[2] & 0x1FFFFFllu) << 42) + (((uint64_t)k[1] & 0x1FFFFFllu) << 21) + ((uint64_t)k[0] & 0x1FFFFFllu);
    }
};

vector<string> split_s(const string &s, const string &delimiter, bool collapse = false) {
    vector<string> res;
    size_t pos_start = 0;
    for (size_t pos_end, delim_len = delimiter.length();
            (pos_end = s.find(delimiter, pos_start)) != string::npos;
            pos_start = pos_end + delim_len)
        if (pos_end != pos_start || !collapse)
            res.push_back(s.substr(pos_start, pos_end - pos_start));
    if (pos_start < s.size() || !collapse)
        res.push_back(s.substr(pos_start));
    return res;
}

vector<int> split_i(const string &s, const string &delimiter) {
    vector<int> res;
    size_t pos_start = 0;
    for (size_t pos_end, delim_len = delimiter.length();
            (pos_end = s.find(delimiter, pos_start)) != string::npos;
            pos_start = pos_end + delim_len)
        if (pos_end != pos_start)
            res.push_back(stoi(s.substr(pos_start, pos_end - pos_start)));
    if (pos_start < s.size())
        res.push_back(stoi(s.substr(pos_start)));
    return res;
}

vector<long> split_l(const string &s, const string &delimiter) {
    vector<long> res;
    size_t pos_start = 0;
    for (size_t pos_end, delim_len = delimiter.length();
            (pos_end = s.find(delimiter, pos_start)) != string::npos;
            pos_start = pos_end + delim_len)
        if (pos_end != pos_start)
            res.push_back(stol(s.substr(pos_start, pos_end - pos_start)));
    if (pos_start < s.size())
        res.push_back(stol(s.substr(pos_start)));
    return res;
}

vector<uint64_t> split_u64(const string &s, const string &delimiter) {
    vector<uint64_t> res;
    size_t pos_start = 0;
    for (size_t pos_end, delim_len = delimiter.length();
            (pos_end = s.find(delimiter, pos_start)) != string::npos;
            pos_start = pos_end + delim_len)
        if (pos_end != pos_start)
            res.push_back(stoul(s.substr(pos_start, pos_end - pos_start)));
    if (pos_start < s.size())
        res.push_back(stoul(s.substr(pos_start)));
    return res;
}

static const char *hexdigit = "0123456789abcdef";
static unsigned char digest[MD5_DIGEST_LENGTH];

string md5(string buf) {
    MD5((const unsigned char *)buf.c_str(), buf.size(), digest);
    stringstream out;
    for (int i = 0; i < MD5_DIGEST_LENGTH; i++)
        out << hexdigit[digest[i] >> 4] << hexdigit[digest[i] & 0x0F];
    return out.str();
}

