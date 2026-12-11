 
#pragma once
#include "config_store.h"
#include "../keybinds.h"
#include "../../features/features.h"

#include <sstream>
#include <iomanip>

namespace crypto
{
    static const std::string kB64Chars =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

    static std::string Base64Encode(const std::string& in)
    {
        std::string out;
        int val = 0, valb = -6;
        for (unsigned char c : in) {
            val = (val << 8) + c;
            valb += 8;
            while (valb >= 0) {
                out.push_back(kB64Chars[(val >> valb) & 0x3F]);
                valb -= 6;
            }
        }
        if (valb > -6) out.push_back(kB64Chars[((val << 8) >> (valb + 8)) & 0x3F]);
        while (out.size() % 4) out.push_back('=');
        return out;
    }

    static std::string Base64Decode(const std::string& in)
    {
        std::string out;
        std::vector<int> T(256, -1);
        for (int i = 0; i < 64; i++) T[kB64Chars[i]] = i;
        int val = 0, valb = -8;
        for (unsigned char c : in) {
            if (T[c] == -1) break;
            val = (val << 6) + T[c];
            valb += 6;
            if (valb >= 0) {
                out.push_back((val >> valb) & 0xFF);
                valb -= 8;
            }
        }
        return out;
    }

}

namespace config {

    inline ConfigBlob blob;        
    inline int selectedIndex = -1;
    inline char newConfigName[64] = "";

    inline void Init() {
        blob = config_store::ReadFromExe();
    }

    inline void Flush() {
        config_store::WriteToExe(blob);
    }

    inline std::string ExportToString(int index) {
        if (index < 0 || index >= (int)blob.entries.size()) return {};

         
        nlohmann::json wrapper;
        wrapper["name"] = blob.entries[index].name;
        wrapper["data"] = nlohmann::json::parse(blob.entries[index].data, nullptr, false);

        return crypto::Base64Encode(wrapper.dump());
    }

    inline bool ImportFromString(const std::string& encoded) {
        std::string raw = crypto::Base64Decode(encoded);
        if (raw.empty()) return false;

        auto wrapper = nlohmann::json::parse(raw, nullptr, false);
        if (wrapper.is_discarded()) return false;
        if (!wrapper.contains("name") || !wrapper.contains("data")) return false;

        std::string name = wrapper["name"].get<std::string>();
        std::string data = wrapper["data"].dump();

         
        ConfigEntry e;
        e.name = name;
        e.data = data;
        blob.entries.push_back(e);
        selectedIndex = (int)blob.entries.size() - 1;
        Flush();

        return true;
    }

    inline std::string Serialize() {
        nlohmann::json j;

        j["mags"]["enabled"] = mags::enabled;
        j["mags"]["range"] = mags::range;
        j["mags"]["visualize"] = mags::visualize;
        j["mags"]["outline"] = mags::outline;
        j["mags"]["color"] = { mags::color[0], mags::color[1], mags::color[2], mags::color[3] };

        j["pullvector"]["enabled"] = pull_vector::enabled;
        j["pullvector"]["distance"] = pull_vector::activation_distance;
        j["pullvector"]["speed"] = pull_vector::air_speed;

        j["bighead"]["enabled"] = bighead::enabled;
        j["bighead"]["aircheck"] = bighead::aircheck;
        j["bighead"]["size"] = bighead::Size;
        j["bighead"]["color"] = { bighead::color[0], bighead::color[1], bighead::color[2], bighead::color[3] };
        j["bighead"]["vis"] = bighead::visualize;

        j["autoboost"]["enabled"] = autoboost::enabled;
        j["autoboost"]["activation_distance"] = autoboost::activation_distance;
        j["autoboost"]["speed"] = autoboost::boost_speed;
        j["autoboost"]["delay"] = autoboost::boost_delay;
       

        j["mag_enh"]["enabled"] = mag_enhancer::enabled;
        j["mag_enh"]["range"] = mag_enhancer::activation_distance;
        j["mag_enh"]["angle"] = mag_enhancer::activation_angle;
        j["mag_enh"]["vis"] = mag_enhancer::visualize;
        j["mag_enh"]["color"] = { mag_enhancer::color[0], mag_enhancer::color[1], mag_enhancer::color[2], mag_enhancer::color[3] };

        j["jumppower"]["enabled"] = jumppower::enabled;
        j["jumppower"]["strength"] = jumppower::strength;
        j["jumppower"]["ignorejpc"] = jumppower::ignorejpc;

        j["autocatch"]["enabled"] = autocatch::enabled;
        j["autocatch"]["aircheck"] = autocatch::aircheck;
        j["autocatch"]["distance"] = autocatch::distance;

        j["angle"]["enabled"] = angle::enabled;
        j["angle"]["notify"] = angle::notify;
        j["angle"]["angle_time"] = angle::angle_time;
        j["angle"]["height"] = angle::height;
        j["angle"]["aircheck"] = angle::aircheck;
        j["ballpath"]["enabled"] = ballpath::enabled;
        j["ballpath"]["outline"] = ballpath::outline;
        j["ballpath"]["color"] = { ballpath::color[0], ballpath::color[1], ballpath::color[2], ballpath::color[3] };
        j["carrier_viz"]["enabled"] = cv::enabled;
        j["carrier_viz"]["dot_color"] = { cv::dot_color[0], cv::dot_color[1], cv::dot_color[2], cv::dot_color[3] };
        j["carrier_viz"]["line_color"] = { cv::line_color[0], cv::line_color[1], cv::line_color[2], cv::line_color[3] };

        j["jumpPoint"]["enabled"] = jumpPoint::enabled;
        j["jumpPoint"]["outline"] = jumpPoint::outline;
        j["jumpPoint"]["color"] = { jumpPoint::color[0], jumpPoint::color[1], jumpPoint::color[2], jumpPoint::color[3] };

        j["rushing"]["enabled"] = rushing::enabled;
        j["blocking"]["enabled"] = blocking::enabled;
        j["blocking"]["blockRange"] = blocking::blockRange;
        j["blocking"]["mode"] = blocking::blockMode;
        j["autoswat"]["enabled"] = autoswat::enabled;
        j["autoswat"]["distance"] = autoswat::distance;

        j["oob"]["enabled"] = oob::enabled;
        j["noRestrictions"]["enabled"] = noRestrictions::enabled;
        j["quicktp"]["enabled"] = quicktp::enabled;
        j["quicktp"]["range"] = quicktp::range;

        j["qba"]["enabled"] = qba::enabled;
        j["qba"]["visualizer"] = qba::visualizer;
        j["qba"]["AimMode"] = qba::AimMode;
        j["qba"]["RequireLock"] = qba::RequireLock;
        j["qba"]["EnsureAccuracy"] = qba::EnsureAccuracy;
        j["qba"]["AutoThrowType"] = qba::AutoThrowType;
        j["qba"]["AntiOOB"]["enabled"] = qba::AntiOOB;
        j["qba"]["AntiOOB"]["x"] = qba::AntiOOBxTolerance;
        j["qba"]["AntiOOB"]["z"] = qba::AntiOOBzTolerance;
        j["qba"]["SmartPass"] = qba::SmartPassing;
        j["qba"]["AutoAngle"] = qba::autoAngle;
        j["kicking"]["enabled"] = kicking::enabled;
        j["kicking"]["angle"] = kicking::angle;
        j["kicking"]["power"] = kicking::power;
        j["kicking"]["accuracy"] = kicking::accuracy;
        j["qba"]["mouse_threshold"] = qba::mouse_threshold;
        j["qba"]["out_color"] = { qba::maunal_mode_out_color[0],qba::maunal_mode_out_color[1], qba::maunal_mode_out_color[2], qba::maunal_mode_out_color[3] };
        j["qba"]["dot_color"] = { qba::manual_mode_dot_color[0], qba::manual_mode_dot_color[1], qba::manual_mode_dot_color[2], qba::manual_mode_dot_color[3] };

        
        for (auto& k : keybinds::binds)
        {
            if (k.hidden)
                continue;

            j["keybinds"][k.label] = k.key;
        }

        std::vector<string> Modes = { "Dime", "Dive", "Fit", "Jump", "Bullet" };
        for (auto& m : Modes)
        {
            auto data = qba::leads[m];
            j["qba"]["modes"][m]["x"] = data.x;
            j["qba"]["modes"][m]["y"] = data.y;
        }


        return j.dump();
    }

    inline void Deserialize(const std::string& data) {
        auto j = nlohmann::json::parse(data, nullptr, false);
        if (j.is_discarded()) return;

        auto get = [&]<typename T>(T & var, const nlohmann::json & node, const std::string & key) {
            if (node.contains(key)) var = node[key].get<T>();
        };

        auto getColor = [&](float* color, const nlohmann::json& node, std::string key = "color") {
            if (node.contains(key) && node[key].size() >= 4) {
                color[0] = node[key][0];
                color[1] = node[key][1];
                color[2] = node[key][2];
                color[3] = node[key][3];
            }
            };

         
        if (j.contains("mags")) {
            auto& m = j["mags"];
            get(mags::enabled, m, "enabled");
            get(mags::range, m, "range");
            get(mags::visualize, m, "visualize");
            get(mags::outline, m, "outline");
            getColor(mags::color, m);
        }

        if (j.contains("bighead"))
        {
            auto& m = j["bighead"];
            get(bighead::enabled, m, "enabled");
            get(bighead::Size, m, "size");
            get(bighead::aircheck, m, "aircheck");
            get(bighead::visualize, m, "vis");
            getColor(bighead::color, m);
        }

        if (j.contains("autoboost"))
        {
            auto& m = j["autoboost"];
            get(autoboost::enabled, m, "enabled");
            get(autoboost::boost_delay, m, "delay");
            get(autoboost::boost_speed, m, "speed");
            get(autoboost::activation_distance, m, "activation_distance");
        }

        if (j.contains("pullvector"))
        {
            auto& m = j["pullvector"];
            get(pull_vector::enabled, m, "enabled");
            get(pull_vector::air_speed, m, "speed");
            get(pull_vector::activation_distance, m, "distance");
        }

        if (j.contains("mag_enh"))
        {
            auto& m = j["mag_enh"];
            get(mag_enhancer::enabled, m, "enabled");
            get(mag_enhancer::activation_angle, m, "angle");
            get(mag_enhancer::activation_distance, m, "range");
            get(mag_enhancer::visualize, m, "vis");
            getColor(mag_enhancer::color, m);
        }

         
        if (j.contains("autocatch")) {
            auto& m = j["autocatch"];
            get(autocatch::enabled, m, "enabled");
            get(autocatch::aircheck, m, "aircheck");
            get(autocatch::distance, m, "distance");
        }

         
        if (j.contains("angle")) {
            auto& m = j["angle"];
            get(angle::enabled, m, "enabled");
            get(angle::notify, m, "notify");
            get(angle::angle_time, m, "angle_time");
            get(angle::height, m, "height");
            get(angle::aircheck, m, "aircheck");
        }

         
        if (j.contains("ballpath")) {
            auto& m = j["ballpath"];
            get(ballpath::enabled, m, "enabled");
            get(ballpath::outline, m, "outline");
            getColor(ballpath::color, m);
        }

        if (j.contains("carrier_viz"))
        {
            auto& m = j["carrier_viz"];
            getColor(cv::dot_color, m, "dot_color");
            getColor(cv::line_color, m, "line_color");
            get(cv::enabled, m, "enabled");
        }
         
        if (j.contains("jumpPoint")) {
            auto& m = j["jumpPoint"];
            get(jumpPoint::enabled, m, "enabled");
            get(jumpPoint::outline, m, "outline");
            getColor(jumpPoint::color, m);
        }

         
        if (j.contains("rushing")) {
            auto& m = j["rushing"];
            get(rushing::enabled, m, "enabled");
        }

         
        if (j.contains("blocking")) {
            auto& m = j["blocking"];
            get(blocking::enabled, m, "enabled");
            get(blocking::blockMode, m, "mode");
            get(blocking::blockRange, m, "blockRange");
        }

         
        if (j.contains("autoswat")) {
            auto& m = j["autoswat"];
            get(autoswat::enabled, m, "enabled");
            get(autoswat::distance, m, "distance");
        }

         
        if (j.contains("oob")) {
            auto& m = j["oob"];
            get(oob::enabled, m, "enabled");
        }

         
        if (j.contains("noRestrictions")) {
            auto& m = j["noRestrictions"];
            get(noRestrictions::enabled, m, "enabled");
        }


        if (j.contains("jumppower"))
        {
            auto& m = j["jumppower"];
            get(jumppower::enabled, m, "enabled");
            get(jumppower::strength, m, "strength");
            get(jumppower::ignorejpc, m, "ignorejpc");
            
        }

         
        if (j.contains("quicktp")) {
            auto& m = j["quicktp"];
            get(quicktp::enabled, m, "enabled");
            get(quicktp::range, m, "range");
        }

         
        if (j.contains("qba")) {
            auto& m = j["qba"];
            get(qba::enabled, m, "enabled");
            get(qba::visualizer, m, "visualizer");
            get(qba::AimMode, m, "AimMode");
            get(qba::RequireLock, m, "RequireLock");
            get(qba::EnsureAccuracy, m, "EnsureAccuracy");
            get(qba::AutoThrowType, m, "AutoThrowType");
            get(qba::autoAngle, m, "AutoAngle");
            get(qba::SmartPassing, m, "SmartPass");
            get(qba::mouse_threshold, m, "mouse_threshold");
            if (m.contains("modes"))
            {
                auto le = m["modes"];
                std::vector<string> modes = { "Dime", "Dive", "Fit", "Jump", "Bullet" };
                for (auto& mo : modes)
                {
                    auto& h = le[mo];
                    qba::leads[mo].x = h["x"];
                    qba::leads[mo].y = h["y"];
                }
            }

            if (m.contains("AntiOOB"))
            {
                auto le = m["AntiOOB"];
                get(qba::AntiOOB, le, "enabled");
                get(qba::AntiOOBxTolerance, le, "x");
                get(qba::AntiOOBzTolerance, le, "z");
            }

            getColor(qba::manual_mode_dot_color, m, "dot_color");
            getColor(qba::maunal_mode_out_color, m, "out_color");
        }

         
        if (j.contains("kicking")) {
            auto& m = j["kicking"];
            get(kicking::enabled, m, "enabled");
            get(kicking::angle, m, "angle");
            get(kicking::power, m, "power");
            get(kicking::accuracy, m, "accuracy");
        } 

        auto& keybinds = j["keybinds"];
        for (auto it = keybinds.begin(); it != keybinds.end(); it++)
        {
            std::string name = it.key();
            SHORT key = it.value().get<SHORT>();
            
            for (auto& b : keybinds::binds)
            {
                if (b.label != name)
                {
                    continue;
                }
                b.key = key;
                break;
            }
        }
    }

    inline void Save(int index) {
        if (index < 0 || index >= (int)blob.entries.size()) return;
        blob.entries[index].data = Serialize();
        Flush();
    }

    inline void Load(int index) {
        if (index < 0 || index >= (int)blob.entries.size()) return;
        Deserialize(blob.entries[index].data);
    }

    inline void Create(const std::string& name) {
        ConfigEntry e;
        e.name = name;
        e.data = Serialize();
        blob.entries.push_back(e);
        Flush();
    }

    inline void Delete(int index) {
        if (index < 0 || index >= (int)blob.entries.size()) return;
        blob.entries.erase(blob.entries.begin() + index);
        selectedIndex = -1;
        Flush();
    }
}