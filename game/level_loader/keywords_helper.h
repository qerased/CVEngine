#ifndef KEYWORDS_HELPER_H
#define KEYWORDS_HELPER_H

#include <string>
#include <unordered_map>

struct kv_helper
{
    using KV = std::unordered_map<std::string, std::string>;

    static std::string trim (const std::string & s)
    {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr (first, last - first + 1);
    }

    static KV parse_kv (std::stringstream & s)
    {
        KV keywords;
        std::string tok;
        while (s >> tok)
        {
            auto eq = tok.find ("=");
            if (eq == std::string::npos) continue;
            std::string k = tok.substr(0, eq);
            std::string v = tok.substr(eq + 1);
            keywords[k] = v;
        }
        return keywords;
    }

    static float getf (const KV & kv, const char * key, float def)
    {
        auto it = kv.find (key);
        return it == kv.end () ? def : std::stof (it->second);
    }


    static int geti (const KV & kv, const char * key, int def)
    {
        auto it = kv.find (key);
        return it == kv.end ()? def : std::stoi(it->second);
    }

    static std::string gets (const KV & kv, const char * key, const std::string & def)
    {
        auto it = kv.find (key);
        return it == kv.end () ? def : it->second;
    }
};

#endif // KEYWORDS_HELPER_H