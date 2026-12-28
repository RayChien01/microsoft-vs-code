#pragma once

#include <string>
#include <cstring>
#include <vector>
#include <SDL3/SDL.h>
//#include <SDL3_image/SDL_image.h>
#include "enemy.h"
#include "tower.h"
#include "bullet.h"
#include "ending_image.h"


class Render
{
    private:
        SDL_Window* window;
        SDL_Renderer* renderer;
        //SDL_Texture* start_img;
        int window_w = 800, window_h = 600;
        std::string format(int num)
        {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%03d", num);
            return std::string(buf);
        }
        float rowToY(int row)
        {
            return (float)((row + 1) * window_h * 0.5f)/4.0f;
        }
    public:
        Render(SDL_Window* w):window(w)
        {
            renderer = SDL_CreateRenderer(window, nullptr);
            SDL_SetRenderLogicalPresentation(renderer, window_w, window_h, SDL_LOGICAL_PRESENTATION_LETTERBOX);
            //start_img = IMG_LoadTexture(renderer, "./assets/start_screen.webp");
        }
        void start_screen(int level = 0)
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            //SDL_RenderTexture(renderer, start_img, nullptr, nullptr);
            {
                const char* c0 = "MICROSOFT";
                const char* c1 = "VS.";
                const char* c2 = "CODE";
                SDL_SetRenderDrawColor(renderer, 100 , 100, 255, 255);
                SDL_SetRenderScale(renderer, 10.0f, 10.0f);
                SDL_RenderDebugText(renderer, ((float)window_w / 10.0f - (float)std::strlen(c0) * 8.0f) / 2.0f, (float)window_h * 1.0f / 4.0f / 10.0f, c0);

                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                SDL_SetRenderScale(renderer, 10.0f, 10.0f);
                SDL_RenderDebugText(renderer, ((float)window_w / 10.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, (float)window_h * 1.0f / 4.0f / 10.0f + 10.0f, c1);

                SDL_SetRenderDrawColor(renderer, 100 , 255, 100, 255);
                SDL_SetRenderScale(renderer, 10.0f, 10.0f);
                SDL_RenderDebugText(renderer, ((float)window_w / 10.0f - (float)std::strlen(c2) * 8.0f) / 2.0f, (float)window_h * 1.0f / 4.0f / 10.0f + 20.0f, c2);

                const char* c3 = "Press any key to continue...";
                SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
                SDL_SetRenderScale(renderer, 3.0f, 3.0f);
                SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c3) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 16.0f, c3);
                SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            }
            SDL_RenderPresent(renderer);
            return;
        }
        void level_start(int level = 0)
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            //SDL_RenderTexture(renderer, start_img, nullptr, nullptr);
            {
                char c0[9]{'L', 'E', 'V', 'E', 'L', ' ', '0', '0', '\0'};
                c0[6] = level / 10 + '0';
                c0[7] = level % 10 + '0';
                SDL_SetRenderDrawColor(renderer, 100, 100, 255, 255);
                SDL_SetRenderScale(renderer, 10.0f, 10.0f);
                SDL_RenderDebugText(renderer, ((float)window_w / 10.0f - (float)std::strlen(c0) * 8.0f) / 2.0f, (float)window_h * 1.0f / 4.0f / 10.0f, c0);

                SDL_SetRenderDrawColor(renderer, 100, 255, 100, 255);
                const char* c1 = "Talk is cheap, show me the code.";
                SDL_SetRenderScale(renderer, 3.0f, 3.0f);
                SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f, c1);
            }
            SDL_RenderPresent(renderer);
            return;
        }
        void ide(const std::vector<std::string>& code, int x, int y, int &line, int level)
        {
            static const int max_line = 25;
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_SetRenderScale(renderer, 2.0f, 2.0f);

            for(int i = 0; i < max_line && line + i < code.size(); i++)
            {
                SDL_RenderDebugText(renderer, 0.0f, (i + 1) * 10.0f, format(line + i).c_str());
                SDL_RenderDebugText(renderer, 28.0f, (i + 1) * 10.0f, code[line + i].c_str());
            }

            float cursor_x = 28.0f + x * 8.0f;
            float cursor_y = (y - line + 1) * 10.0f;

            if(y - line < max_line)
            {
                SDL_FRect block = { cursor_x, cursor_y, 8.0f, 8.0f };
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                SDL_RenderFillRect(renderer, &block);
                if(x < code[y].length())
                {
                    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                    char ch[2] = { code[y][x], '\0' };
                        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                        SDL_RenderDebugText(renderer, cursor_x, cursor_y, ch);
                }
            }

            std::string msg = "Level " + std::to_string(level) + ". ctrl + X: save and compile";
            char* c3 = new char[msg.length() + 1];
            strcpy(c3, msg.c_str());
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255);
            constexpr float prompt_scale = 2.0f;
            const float prompt_x = ((float)window_w / prompt_scale - (float)std::strlen(c3) * 8.0f) / 2.0f;
            const float prompt_y = ((float)window_h * 3.0f / 4.0f + 72.0f) / prompt_scale;
            SDL_SetRenderScale(renderer, prompt_scale, prompt_scale);
            SDL_RenderDebugText(renderer, prompt_x, prompt_y, c3);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);

            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_RenderPresent(renderer);
        }

        void fight(Enemy* enemies[][800], Tower* towers[][4], const std::vector<Bullet>& bullets, int tokens, int round)
        {
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            std::string info = "tokens: ";
            info += std::to_string(tokens);
            info += "    time: ";
            info += std::to_string(round);

            char* cinfo = new char[info.length() + 1];
            std::strcpy(cinfo, info.c_str());
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(cinfo) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f, cinfo);
            delete[] cinfo;
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);

            SDL_FRect frect;
            for(int i = 0; i < 4; i++)
            {
                for(int j = 0; j < 800; j++)
                {
                    if(enemies[i][j] == nullptr)
                        continue;
                    switch (enemies[i][j]->get_type())
                    {
                        case EnemyType::Windows:
                            switch (enemies[i][j]->get_stage())
                            {
                                case 0:
                                    SDL_SetRenderDrawColor(renderer, 242, 80, 34, 255);
                                    frect = {(float)enemies[i][j]->get_x(), rowToY(i) - 21.0f, 20.0f, 20.0f};
                                    SDL_RenderFillRect(renderer, &frect);
                                case 1:
                                    SDL_SetRenderDrawColor(renderer, 0, 164, 239, 255);
                                    frect = {(float)enemies[i][j]->get_x(), rowToY(i) + 1.0f, 20.0f, 20.0f};
                                    SDL_RenderFillRect(renderer, &frect);
                                case 2:
                                    SDL_SetRenderDrawColor(renderer, 127, 186, 0, 255);
                                    frect = {(float)enemies[i][j]->get_x() + 22.0f, rowToY(i) - 21.0f, 20.0f, 20.0f};
                                    SDL_RenderFillRect(renderer, &frect);
                                case 3:
                                    SDL_SetRenderDrawColor(renderer, 255, 185, 0, 255);
                                    frect = {(float)enemies[i][j]->get_x() + 22.0f, rowToY(i) + 1.0f, 20.0f, 20.0f};
                                    SDL_RenderFillRect(renderer, &frect);
                                    break;
                            }
                            j += enemies[i][j]->get_width() - 1;
                            break;
                        case EnemyType::Word:
                            {
                                const int paper_count = 4 - enemies[i][j]->get_stage();
                                const float paper_x = static_cast<float>(enemies[i][j]->get_x()) + 7.0f;
                                const float paper_y = rowToY(i) - 18.0f;
                                constexpr float paper_width = 28.0f;
                                constexpr float paper_height = 36.0f;
                                constexpr float paper_offset = 3.0f;

                                for(int page = paper_count - 1; page >= 0; page--)
                                {
                                    frect = {
                                        paper_x - page * paper_offset,
                                        paper_y + page * paper_offset,
                                        paper_width,
                                        paper_height
                                    };
                                    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                                    SDL_RenderFillRect(renderer, &frect);
                                    SDL_SetRenderDrawColor(renderer, 192, 192, 192, 255);
                                    SDL_RenderRect(renderer, &frect);
                                }
                                SDL_SetRenderDrawColor(renderer, 0, 80, 255, 255);
                                SDL_RenderDebugText(renderer, paper_x + 10.0f, paper_y + 14.0f, "W");
                                j += enemies[i][j]->get_width() - 1;
                            }
                            break;
                        case EnemyType::Excel:
                            {
                                const float excel_x = static_cast<float>(enemies[i][j]->get_x()) + 1.0f;
                                const float excel_y = rowToY(i) - 20.0f;
                                for(int cell_row = enemies[i][j]->get_stage(); cell_row < 4; cell_row++)
                                {
                                    frect = {excel_x, excel_y + cell_row * 10.0f, 40.0f, 10.0f};
                                    SDL_SetRenderDrawColor(renderer, 0, 105, 55, 255);
                                    SDL_RenderFillRect(renderer, &frect);
                                    SDL_SetRenderDrawColor(renderer, 0, 70, 38, 255);
                                    SDL_RenderRect(renderer, &frect);
                                }
                                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                                SDL_SetRenderScale(renderer, 2.0f, 2.0f);
                                SDL_RenderDebugText(renderer, (excel_x + 12.0f) / 2.0f, (excel_y + 12.0f) / 2.0f, "E");
                                SDL_SetRenderScale(renderer, 1.0f, 1.0f);
                                j += enemies[i][j]->get_width() - 1;
                            }
                            break;
                        default: break;
                    }
                }
            }

            for(int i = 0; i < bullets.size(); i++)
            {
                char label[20];
                switch (bullets[i].get_type())
                {
                    case BulletType::RightArrow:
                        std::strcpy(label, ">>");
                        SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255);
                        SDL_SetRenderScale(renderer, 2.0f, 2.0f);
                        SDL_RenderDebugText(renderer, bullets[i].get_x() / 2.0f, rowToY(bullets[i].get_row()) / 2.0f, label);
                        SDL_SetRenderScale(renderer, 1.0f, 1.0f);
                        break;
                }
            }

            for(int i = 0; i < 4; i++)
            {
                for(int j = 0; j < 4; j++)
                {
                    if(towers[i][j] == nullptr) continue;

                    const std::string label = getTowerText(towers[i][j]->get_type());
                    if(label.empty()) continue;

                    SDL_SetRenderDrawColor(renderer, 255.0 - towers[i][j]->get_hp_ratio() * 255.0, towers[i][j]->get_hp_ratio() * 255.0, 0, 255);
                    SDL_SetRenderScale(renderer, 2.0f, 2.0f);
                    SDL_RenderDebugText(
                        renderer,
                        (towerCellRightEdgeX(j) - static_cast<float>(label.length()) * 16.0f) / 2.0f,
                        rowToY(i) / 2.0f,
                        label.c_str());
                    SDL_SetRenderScale(renderer, 1.0f, 1.0f);
                }
            }

            const char* c3 = "ctrl + C: abort";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255);
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c3) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 24.0f, c3);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);

            SDL_RenderPresent(renderer);
        }

        void wrongAnswer()
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            const char* c1 = "WA";
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_SetRenderScale(renderer, 20.0f, 20.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 20.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, (float)window_h * 1.0f / 4.0f / 20.0f, c1);

            const char* c2 = "Wrong Answer";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c2) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 8.0f, c2);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);

            const char* c3 = "Press any key to continue...";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c3) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 16.0f, c3);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_RenderPresent(renderer);
            return;
        }
        void accept()
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            const char* c1 = "AC";
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
            SDL_SetRenderScale(renderer, 20.0f, 20.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 20.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, (float)window_h * 1.0f / 4.0f / 20.0f, c1);

            const char* c2 = "Accepted";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c2) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 8.0f, c2);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);

            const char* c3 = "Press any key to continue...";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c3) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 16.0f, c3);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_RenderPresent(renderer);
            return;
        }

        void level_nine_start()
        {

            
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            const char* c1 = "FINAL BOSS";
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_SetRenderScale(renderer, 5.0f, 5.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 5.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, ((float)window_h / 5.0f - 8.0f) / 2.0f, c1);

            std::string error_msg = "Same enemies in level 8. After 30s,";
            char* cmsg = new char[error_msg.length() + 1];
            strcpy(cmsg, error_msg.c_str());
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255);
            SDL_SetRenderScale(renderer, 2.0f, 2.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 2.0f - (float)std::strlen(cmsg) * 8.0f) / 2.0f, (float)window_h * 5.0f / 8.0f / 2.0f - 8.0f, cmsg);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            delete[] cmsg;

            error_msg = "Bill Gates randomly stoles up to 5 tokens/s.";
            cmsg = new char[error_msg.length() + 1];
            strcpy(cmsg, error_msg.c_str());
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255);
            SDL_SetRenderScale(renderer, 2.0f, 2.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 2.0f - (float)std::strlen(cmsg) * 8.0f) / 2.0f, (float)window_h * 5.0f / 8.0f / 2.0f, cmsg);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            delete[] cmsg;

            const char* c3 = "Press any key to continue...";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c3) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 16.0f, c3);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_RenderPresent(renderer);
            return;
        }

        void compile_error(std::string error_msg)
        {

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            const char* c1 = "CE";
            SDL_SetRenderDrawColor(renderer, 255, 255, 50, 255);
            SDL_SetRenderScale(renderer, 20.0f, 20.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 20.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, (float)window_h * 1.0f / 4.0f / 20.0f, c1);

            char* cmsg = new char[error_msg.length() + 1];
            strcpy(cmsg, error_msg.c_str());
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255);
            SDL_SetRenderScale(renderer, 2.0f, 2.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 2.0f - (float)std::strlen(cmsg) * 8.0f) / 2.0f, (float)window_h * 5.0f / 8.0f / 2.0f, cmsg);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            delete[] cmsg;

            const char* c2 = "Compilation Error";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c2) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 8.0f, c2);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);

            const char* c3 = "Press any key to continue...";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c3) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 16.0f, c3);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_RenderPresent(renderer);
            return;
        }


        void run_error()
        {

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            const char* c1 = "RE";
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_SetRenderScale(renderer, 20.0f, 20.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 20.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, (float)window_h * 1.0f / 4.0f / 20.0f, c1);

            const char* c2 = "Runtime Error";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c2) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 8.0f, c2);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);

            const char* c3 = "Press any key to continue...";
            SDL_SetRenderDrawColor(renderer, 255 , 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c3) * 8.0f) / 2.0f, (float)window_h * 3.0f / 4.0f / 3.0f + 16.0f, c3);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_RenderPresent(renderer);
            return;
        }

        void ending(Uint64 total_ms, int wa_count, int re_count, int ce_count)
        {
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);

            const float cell = (float)window_w / (float)ending_columns;
            for(int i = 0; i < ending_rows; i++)
            {
                for(int j = 0; j < ending_columns; j++)
                {
                    const unsigned char* color = ending_palette[ending_pixels[i][j] - 'a'];
                    SDL_FRect pixel = {j * cell, i * cell, cell, cell};
                    SDL_SetRenderDrawColor(renderer, color[0], color[1], color[2], 255);
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }

            const char* c1 = "Linus: GOOD JOB!";
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
            SDL_SetRenderScale(renderer, 5.0f, 5.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 5.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, 464.0f / 5.0f, c1);

            const int total_seconds = (int)(total_ms / 1000);
            char c2[96];
            std::snprintf(c2, sizeof(c2), "TIME %02d:%02d:%02d   WA %d   RE %d   CE %d",
                total_seconds / 3600, total_seconds / 60 % 60, total_seconds % 60, wa_count, re_count, ce_count);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_SetRenderScale(renderer, 2.0f, 2.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 2.0f - (float)std::strlen(c2) * 8.0f) / 2.0f, 520.0f / 2.0f, c2);

            const char* c3 = "Press any key to exit...";
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255 * ((SDL_GetTicks() / 1000) % 2));
            SDL_SetRenderScale(renderer, 3.0f, 3.0f);
            SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c3) * 8.0f) / 2.0f, 555.0f / 3.0f, c3);
            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_RenderPresent(renderer);
        }
};
