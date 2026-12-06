#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <termios.h>
#include <unistd.h>

#include "geo_types.hpp"
#include "geojson_loader.hpp"
#include "kitty_canvas.hpp"
#include "ww1.hpp"

class RawMode
{
public:
    RawMode()
    {
        tcgetattr(STDIN_FILENO, &orig_);
        termios raw = orig_;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    }

    ~RawMode()
    {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_);
    }

private:
    termios orig_{};
};

int main()
{
    std::vector<Ww1MonthStage> stages = build_ww1_monthly_stages();
    if (stages.empty())
    {
        std::cerr << "No WW1 stages available.\n";
        return 1;
    }

    EuropeMap fallback_1914 = load_europe_geojson(1914, "data/world_1914.geojson");
    std::unordered_map<std::string, EuropeMap> loaded_maps;
    loaded_maps["data/world_1914.geojson"] = fallback_1914;

    for (const auto& s : stages)
    {
        if (loaded_maps.find(s.geojson_path) == loaded_maps.end())
        {
            EuropeMap m = load_europe_geojson(s.year, s.geojson_path);
            if (m.shapes.empty() && !fallback_1914.shapes.empty())
            {
                m = fallback_1914;
                m.year = s.year;
            }
            loaded_maps[s.geojson_path] = std::move(m);
        }
    }

    KittyCanvas canvas(1280, 760);
    std::vector<KittyCanvas::RgbaBuffer> cache(stages.size());
    std::vector<bool> baked(stages.size(), false);

    size_t idx = 0;
    RawMode raw;

    auto show_stage = [&](size_t i)
    {
        if (!baked[i])
        {
            const EuropeMap& base_map = loaded_maps.at(stages[i].geojson_path);
            cache[i] = canvas.bake_map(base_map, &stages[i]);
            baked[i] = true;
        }

        std::string info = "[" + stages[i].label + "]  (" +
                           std::to_string(i + 1) + "/" + std::to_string(stages.size()) + ")" +
                           "  [<- / -> : Month | q : Quit]";
        canvas.render_rgba(cache[i], info);
    };

    show_stage(idx);

    char ch;
    while (read(STDIN_FILENO, &ch, 1) == 1)
    {
        if (ch == 'q')
        {
            break;
        }
        if (ch == '\033')
        {
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) == 1 && read(STDIN_FILENO, &seq[1], 1) == 1)
            {
                if (seq[0] == '[')
                {
                    if (seq[1] == 'C')
                    {
                        idx = (idx + 1) % stages.size();
                        show_stage(idx);
                    }
                    else if (seq[1] == 'D')
                    {
                        idx = (idx + stages.size() - 1) % stages.size();
                        show_stage(idx);
                    }
                }
            }
        }
    }

    return 0;
}
