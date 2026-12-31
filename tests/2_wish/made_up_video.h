/* made_up_video.h: a reading of a video in which Eldreda's dancer goes by lines that wish.exe is not told.
 * In:     build/tools/change.exe, build/tools/weigh.exe; the made-up dance of made_up_moves.h; lines "change" for the dancer in the video
 * Out:    the reading, as large as the studio's floor has her
 * It comes behind made_up_moves.h and open_wish.h. */
#pragma once

static bool has_eyes;                                        /* the reading names eyes; it does so in place of the shoulders, which nobody asks for */
static int hidden_until;                                     /* pictures; in every tenth up to there the video does not show her left hand surely */
static double wanders;                                       /* m to one side in each second; so she goes on in the video, and ours stands */

/* Eldreda in the video goes as she does in that dance, as large as the studio's floor has her. */
static void film(const char *dance)
{
    static const struct { int joint, bone; } IS[] = { { J_HIPS, PELVIS }, { J_SPINE1, SPINE1 }, { J_SPINE2, SPINE2 }, { J_CHEST, SPINE2 }, { J_NECK1, NECK }, { J_NECK2, NECK }, { J_HEAD, HEAD } },
        OF_SIDE[] = { { J_SHOULDER, UPPER_ARM }, { J_ARM, UPPER_ARM }, { J_FOREARM, FOREARM }, { J_HAND, HAND }, { J_LEG, THIGH }, { J_SHIN, CALF }, { J_FOOT, FOOT }, { J_BALL, TOE }, { J_TIPS, TOE } };
    const struct result r = carried(dance);
    int bones[JOINTS];
    for (int i = 0; i < _countof(IS); i++) bones[IS[i].joint] = IS[i].bone;
    for (int i = 0; i < _countof(OF_SIDE); i++) { bones[OF_SIDE[i].joint] = OF_SIDE[i].bone; bones[OF_SIDE[i].joint + J_RIGHT] = OF_SIDE[i].bone + RIGHT; }
    if (has_eyes) for (int right = 0; right < 2; right++) bones[J_SHOULDER + right * J_RIGHT] = EYE + right * RIGHT;
    JOINT_NAMES[J_SHOULDER] = has_eyes ? "Eye" : "Shoulder";
    read_her(ELDREDA);
    for (int p = 0; p < PICTURES; p++) {
        const double f = min(max((atof(READING_BEGINS) + p / 60.0 - atof(SONG_BEGINS)) * 60, 0), FRAMES - 1), share = f - (int)f;
        const struct posed a = pose(&r, ELDREDA, 0, (int)f), b = pose(&r, ELDREDA, 0, min((int)f + 1, FRAMES - 1));
        for (int j = 0; j < JOINTS; j++) {
            struct place at = sum(by(a.at[bones[j]], 1 - share), by(b.at[bones[j]], share));
            if (j == J_TIPS || j == J_TIPS + J_RIGHT) at.z += 0.05;
            const double larger = atof(STUDIO_LARGER);
            double seen[3];
            seen_by_camera((double[]){ (MADE_UP[ELDREDA].mark[0] + at.x) / larger + wanders * p / 60, at.y / larger, (MADE_UP[ELDREDA].mark[1] + at.z) / larger }, seen);
            for (int k = 0; k < 3; k++) places[p][j][k] = (float)seen[k];
            points[p][j][2] = j == J_HAND && p < hidden_until && p % 10 == 0 ? 0.0f : 1.0f;
            for (int k = 0; k < 2; k++) points[p][j][k] = (float)(seen[k] / seen[2] * FOCAL + MIDDLE[k]);
        }
    }
    write_earlier_reading(ELDREDA);
}

static void dance_in_video(const char *lines)                /* before wish.exe opens: it reads the video once for all */
{
    put_text(lines, "work.txt");
    forget("video");
    check(run("build\\tools\\change.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\work.txt --into " HERE_NARROW "\\out\\one Two") == 0 &&
          run("build\\tools\\weigh.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\out\\one\\work.txt --into " HERE_NARROW "\\out\\video Two") == 0, "the dancer in the video goes so");
    forget("one");
    film("video");
    put_text("", "work.txt");
}
