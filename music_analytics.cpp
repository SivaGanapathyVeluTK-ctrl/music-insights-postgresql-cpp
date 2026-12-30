
#include <iostream>
#include <string>
#include <limits>
#include <exception>
#include <pqxx/pqxx>

using namespace std;

void popularityAnalysis(pqxx::connection& conn)
{
    try
    {
        pqxx::work txn{ conn };

        pqxx::result popularTracks = txn.exec(
            "SELECT track_id, track_name, popularity "
            "FROM tracks "
            "WHERE popularity IS NOT NULL "
            "ORDER BY popularity DESC "
            "LIMIT 10"
        );

        cout << "\n========== TOP 10 POPULAR TRACKS ==========\n";

        if (popularTracks.empty())
        {
            cout << "No records found!\n";
        }

        for (const auto& row : popularTracks)
        {
            cout << "\nTrack ID: "
                << row["track_id"].c_str();

            cout << "\nTrack Name: "
                << (row["track_name"].is_null()
                    ? "N/A" : row["track_name"].c_str());

            cout << "\nPopularity: "
                << row["popularity"].as<int>();

            cout << "\n-----------------------------------\n";
        }


        pqxx::result leastTracks = txn.exec(
            "SELECT track_id, track_name, popularity "
            "FROM tracks "
            "WHERE popularity IS NOT NULL "
            "ORDER BY popularity ASC "
            "LIMIT 10"
        );

        cout << "\n========== LEAST 10 POPULAR TRACKS ==========\n";

        if (leastTracks.empty())
        {
            cout << "No records found!\n";
        }

        for (const auto& row : leastTracks)
        {
            cout << "\nTrack ID: "
                << row["track_id"].c_str();

            cout << "\nTrack Name: "
                << (row["track_name"].is_null()
                    ? "N/A" : row["track_name"].c_str());

            cout << "\nPopularity: "
                << row["popularity"].as<int>();

            cout << "\n-----------------------------------\n";
        }



        pqxx::result statistics = txn.exec(
            "SELECT "
            "COUNT(popularity), "
            "ROUND(AVG(popularity)::numeric, 2), "
            "MAX(popularity), "
            "MIN(popularity) "
            "FROM tracks"
        );

        cout << "\n========== OVERALL POPULARITY STATISTICS ==========\n";

        if (!statistics.empty())
        {
            const auto& row = statistics[0];

            cout << "\nTotal Tracks: "
                << row[0].as<long long>();

            cout << "\nAverage Popularity: "
                << (row[1].is_null()
                    ? "N/A" : row[1].c_str());

            cout << "\nHighest Popularity: "
                << (row[2].is_null()
                    ? "N/A" : row[2].c_str());

            cout << "\nLowest Popularity: "
                << (row[3].is_null()
                    ? "N/A" : row[3].c_str());
        }

        cout << "\n===================================================\n";


        pqxx::result classification = txn.exec(

            "WITH popularity_classification AS ( "

            "SELECT "
            "track_id, "

            "CASE "
            "WHEN popularity IS NULL THEN 'Unknown' "
            "WHEN popularity >= 70 THEN 'High Popularity' "
            "WHEN popularity >= 40 THEN 'Medium Popularity' "
            "ELSE 'Low Popularity' "
            "END AS popularity_category "

            "FROM tracks "

            ") "

            "SELECT "
            "popularity_category, "
            "COUNT(*) AS track_count, "

            "ROUND( "
            "COUNT(*) * 100.0 / SUM(COUNT(*)) OVER(), "
            "2 "
            ") AS percentage "

            "FROM popularity_classification "

            "GROUP BY popularity_category "

            "ORDER BY track_count DESC"
        );

        cout << "\n========== POPULARITY CLASSIFICATION ==========\n";

        if (classification.empty())
        {
            cout << "No classification records found!\n";
        }

        for (const auto& row : classification)
        {
            cout << "\nCategory: "
                << row[0].c_str();

            cout << "\nTrack Count: "
                << row[1].as<long long>();

            cout << "\nPercentage: "
                << row[2].c_str() << "%";

            cout << "\n-----------------------------------\n";
        }


        pqxx::result popularAlbums = txn.exec(

            "SELECT "
            "album_name, "
            "COUNT(*) AS total_tracks, "
            "ROUND(AVG(popularity)::numeric, 2) AS avg_popularity "

            "FROM tracks "

            "WHERE album_name IS NOT NULL "
            "AND popularity IS NOT NULL "

            "GROUP BY album_name "

            "HAVING COUNT(*) >= 2 "

            "ORDER BY avg_popularity DESC "

            "LIMIT 10"
        );

        cout << "\n========== TOP 10 POPULAR ALBUMS ==========\n";

        if (popularAlbums.empty())
        {
            cout << "No album records found!\n";
        }

        for (const auto& row : popularAlbums)
        {
            cout << "\nAlbum Name: "
                << row["album_name"].c_str();

            cout << "\nTotal Tracks: "
                << row["total_tracks"].c_str();

            cout << "\nAverage Popularity: "
                << row["avg_popularity"].c_str();

            cout << "\n-----------------------------------\n";
        }

        txn.commit();

        cout << "\nPopularity Analysis Completed Successfully!\n";
    }

    catch (const exception& e)
    {
        cerr << "\nPopularity Analysis Error: "
            << e.what() << '\n';
    }
}


void genreAnalysis(pqxx::connection& conn)
{
    try
    {
        pqxx::work txn{ conn };

        pqxx::result genreResult = txn.exec(

            "SELECT "
            "g.genre_name, "
            "COUNT(DISTINCT t.track_id) AS total_tracks, "
            "ROUND(AVG(t.popularity), 2) AS avg_popularity, "
            "ROUND(AVG(t.energy)::numeric, 2) AS avg_energy, "
            "ROUND(AVG(t.danceability)::numeric, 2) AS avg_danceability, "
            "ROUND(AVG(t.tempo)::numeric, 2) AS avg_tempo, "
            "ROUND(AVG(t.valence)::numeric, 2) AS avg_valence, "
            "ROUND(AVG(t.acousticness)::numeric, 2) AS avg_acousticness, "
            "ROUND(AVG(t.instrumentalness)::numeric, 2) AS avg_instrumentalness, "
            "ROUND(AVG(t.speechiness)::numeric, 2) AS avg_speechiness, "
            "ROUND(AVG(t.loudness)::numeric, 2) AS avg_loudness "

            "FROM tracks AS t "

            "JOIN track_genres AS tg "
            "ON t.track_id = tg.track_id "

            "JOIN genre AS g "
            "ON tg.genre_id = g.genre_id "

            "GROUP BY g.genre_id, g.genre_name "

            "ORDER BY avg_popularity DESC"
        );

        cout << "\n========== GENRE PERFORMANCE ANALYSIS ==========\n";

        if (genreResult.empty())
        {
            cout << "No genre records found!\n";
        }

        for (const auto& row : genreResult)
        {
            cout << "\nGenre: "
                << row["genre_name"].c_str();

            cout << "\nTotal Tracks: "
                << row["total_tracks"].c_str();

            cout << "\nAverage Popularity: "
                << row["avg_popularity"].c_str();

            cout << "\nAverage Energy: "
                << row["avg_energy"].c_str();

            cout << "\nAverage Danceability: "
                << row["avg_danceability"].c_str();

            cout << "\nAverage Tempo: "
                << row["avg_tempo"].c_str();

            cout << "\nAverage Valence: "
                << row["avg_valence"].c_str();

            cout << "\nAverage Acousticness: "
                << row["avg_acousticness"].c_str();

            cout << "\nAverage Instrumentalness: "
                << row["avg_instrumentalness"].c_str();

            cout << "\nAverage Speechiness: "
                << row["avg_speechiness"].c_str();

            cout << "\nAverage Loudness: "
                << row["avg_loudness"].c_str();

            cout << "\n-----------------------------------------\n";
        }


        pqxx::result rankingResult = txn.exec(

            "WITH genre_metrics AS ( "

            "SELECT "
            "g.genre_id, "
            "g.genre_name, "
            "AVG(t.popularity)::numeric AS avg_popularity, "
            "AVG(t.energy)::numeric AS avg_energy, "
            "AVG(t.danceability)::numeric AS avg_danceability "

            "FROM tracks t "

            "JOIN track_genres tg "
            "ON t.track_id = tg.track_id "

            "JOIN genre g "
            "ON g.genre_id = tg.genre_id "

            "GROUP BY g.genre_id, g.genre_name "

            "), "

            "metric_ranking AS ( "

            "SELECT "
            "m.metric_name, "
            "gm.genre_name, "
            "m.metric_value, "

            "RANK() OVER ( "
            "PARTITION BY m.metric_name "
            "ORDER BY m.metric_value DESC NULLS LAST "
            ") AS metric_rank "

            "FROM genre_metrics gm "

            "CROSS JOIN LATERAL ( "

            "VALUES "
            "('Popularity', gm.avg_popularity), "
            "('Energy', gm.avg_energy), "
            "('Danceability', gm.avg_danceability) "

            ") AS m(metric_name, metric_value) "

            ") "

            "SELECT "
            "metric_name, "
            "genre_name, "
            "ROUND(metric_value, 2) AS average_value "

            "FROM metric_ranking "

            "WHERE metric_rank = 1 "

            "ORDER BY metric_name"
        );

        cout << "\n========== TOP GENRE BY METRIC ==========\n";

        if (rankingResult.empty())
        {
            cout << "No ranking records found!\n";
        }

        for (const auto& row : rankingResult)
        {
            cout << "\nMetric: "
                << row["metric_name"].c_str();

            cout << "\nTop Genre: "
                << row["genre_name"].c_str();

            cout << "\nAverage Value: "
                << row["average_value"].c_str();

            cout << "\n-----------------------------------------\n";
        }

        txn.commit();
    }

    catch (const exception& e)
    {
        cerr << "\nGenre Analysis Error: "
            << e.what() << '\n';
    }
}



void artistAnalytics(pqxx::connection& conn)
{
    try
    {
        pqxx::work txn{ conn };

        pqxx::result topArtists = txn.exec(
            "SELECT "
            "TRIM(a.artist_name) AS artist_name, "
            "COUNT(DISTINCT t.track_id) AS track_count "
            "FROM tracks AS t "
            "CROSS JOIN LATERAL "
            "UNNEST(STRING_TO_ARRAY(t.artists, ';')) AS a(artist_name) "
            "WHERE t.artists IS NOT NULL "
            "AND TRIM(a.artist_name) <> '' "
            "GROUP BY TRIM(a.artist_name) "
            "ORDER BY track_count DESC "
            "LIMIT 10"
        );

        cout << "\n========================================\n";
        cout << "     TOP 10 ARTISTS BY TRACK COUNT\n";
        cout << "========================================\n";

        if (topArtists.empty())
        {
            cout << "No artist records found.\n";
        }
        else
        {
            for (const auto& row : topArtists)
            {
                cout << "\nArtist Name : " << row[0].c_str();
                cout << "\nTrack Count : " << row[1].as<long long>();
                cout << "\n----------------------------------------\n";
            }
        }



        pqxx::result popularArtists = txn.exec(
            "SELECT "
            "TRIM(a.artist_name) AS artist_name, "
            "COUNT(DISTINCT t.track_id) AS track_count, "
            "ROUND(AVG(t.popularity)::numeric, 2) AS avg_popularity "
            "FROM tracks AS t "
            "CROSS JOIN LATERAL "
            "UNNEST(STRING_TO_ARRAY(t.artists, ';')) AS a(artist_name) "
            "WHERE t.artists IS NOT NULL "
            "AND TRIM(a.artist_name) <> '' "
            "GROUP BY TRIM(a.artist_name) "
            "ORDER BY avg_popularity DESC "
            "LIMIT 10"
        );

        cout << "\n========================================\n";
        cout << " TOP 10 ARTISTS BY AVERAGE POPULARITY\n";
        cout << "========================================\n";

        if (popularArtists.empty())
        {
            cout << "No artist records found.\n";
        }
        else
        {
            for (const auto& row : popularArtists)
            {
                cout << "\nArtist Name      : " << row[0].c_str();
                cout << "\nTrack Count      : " << row[1].as<long long>();
                cout << "\nAverage Popularity: " << row[2].c_str();
                cout << "\n----------------------------------------\n";
            }
        }

        pqxx::result collaborations = txn.exec(
            "WITH track_artist AS ( "
            "    SELECT DISTINCT "
            "        TRIM(a.artist_name) AS artist_name, "
            "        t.track_id, "
            "        t.track_name, "
            "        t.popularity "
            "    FROM tracks AS t "
            "    CROSS JOIN LATERAL "
            "        UNNEST(STRING_TO_ARRAY(t.artists, ';')) AS a(artist_name) "
            "    WHERE t.artists IS NOT NULL "
            "      AND TRIM(a.artist_name) <> '' "
            "), "
            "collaboration AS ( "
            "    SELECT "
            "        a1.artist_name AS artist_1, "
            "        a2.artist_name AS artist_2, "
            "        a1.track_id "
            "    FROM track_artist AS a1 "
            "    JOIN track_artist AS a2 "
            "      ON a1.track_id = a2.track_id "
            "     AND a1.artist_name < a2.artist_name "
            ") "
            "SELECT "
            "    artist_1, "
            "    artist_2, "
            "    COUNT(DISTINCT track_id) AS collaboration_count "
            "FROM collaboration "
            "GROUP BY artist_1, artist_2 "
            "ORDER BY collaboration_count DESC "
            "LIMIT 10"
        );

        cout << "\n========================================\n";
        cout << "       TOP 10 ARTIST COLLABORATIONS\n";
        cout << "========================================\n";

        if (collaborations.empty())
        {
            cout << "No collaboration records found.\n";
        }
        else
        {
            for (const auto& row : collaborations)
            {
                cout << "\nArtist 1 : " << row[0].c_str();
                cout << "\nArtist 2 : " << row[1].c_str();
                cout << "\nNumber of Collaborations : "
                    << row[2].as<long long>();

                cout << "\n----------------------------------------\n";
            }
        }

        txn.commit();

    }
    catch (const std::exception& e)
    {
        cerr << "\nArtist Analysis Error: "
            << e.what() << endl;
    }
}


void musicSearch(pqxx::connection& conn)
{
    int searchChoice;

    cout << "\n========== MUSIC SEARCH ==========\n";
    cout << "1. Search by Track Name\n";
    cout << "2. Search by Artist\n";
    cout << "3. Search by Genre\n";
    cout << "4. Back to Main Menu\n";
    cout << "==================================\n";

    cout << "Enter your choice: ";

    if (!(cin >> searchChoice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input!\n";
        return;
    }

    if (searchChoice == 4)
        return;

    if (searchChoice < 1 || searchChoice > 3)
    {
        cout << "Invalid choice!\n";
        return;
    }

    string keyword;

    cout << "Enter search keyword: ";
    getline(cin >> ws, keyword);

    if (keyword.empty())
    {
        cout << "Search keyword cannot be empty!\n";
        return;
    }

    try
    {
        pqxx::work txn{ conn };

        pqxx::result result;

        string safeKeyword = txn.quote(keyword);

        if (searchChoice == 1)
        {
            string query =
                "SELECT track_id, track_name, artists, "
                "album_name, popularity "
                "FROM tracks "
                "WHERE track_name ILIKE '%' || " +
                safeKeyword +
                " || '%' "
                "ORDER BY popularity DESC NULLS LAST "
                "LIMIT 20";

            result = txn.exec(query);
        }

      
        else if (searchChoice == 2)
        {
            string query =
                "SELECT track_id, track_name, artists, "
                "album_name, popularity "
                "FROM tracks "
                "WHERE artists ILIKE '%' || " +
                safeKeyword +
                " || '%' "
                "ORDER BY popularity DESC NULLS LAST "
                "LIMIT 20";

            result = txn.exec(query);
        }


        else if (searchChoice == 3)
        {
            string query =
                "SELECT t.track_id, t.track_name, "
                "t.artists, g.genre_name, t.popularity "
                "FROM tracks AS t "
                "JOIN track_genres AS tg "
                "ON t.track_id = tg.track_id "
                "JOIN genre AS g "
                "ON tg.genre_id = g.genre_id "
                "WHERE g.genre_name ILIKE '%' || " +
                safeKeyword +
                " || '%' "
                "ORDER BY t.popularity DESC NULLS LAST "
                "LIMIT 20";

            result = txn.exec(query);
        }

        cout << "\n========== SEARCH RESULTS ==========\n";

        if (result.empty())
        {
            cout << "No matching records found!\n";
        }
        else
        {
            for (const auto& row : result)
            {
                cout << "\nTrack ID: "
                    << row["track_id"].c_str();

                cout << "\nTrack Name: "
                    << (row["track_name"].is_null()
                        ? "N/A"
                        : row["track_name"].c_str());

                cout << "\nArtist: "
                    << (row["artists"].is_null()
                        ? "N/A"
                        : row["artists"].c_str());

                if (searchChoice == 3)
                {
                    cout << "\nGenre: "
                        << (row["genre_name"].is_null()
                            ? "N/A"
                            : row["genre_name"].c_str());
                }
                else
                {
                    cout << "\nAlbum: "
                        << (row["album_name"].is_null()
                            ? "N/A"
                            : row["album_name"].c_str());
                }

                cout << "\nPopularity: "
                    << (row["popularity"].is_null()
                        ? -1
                        : row["popularity"].as<int>());

                cout << "\n-----------------------------------\n";
            }

            cout << "\nTotal records found: "
                << result.size() << '\n';
        }

        txn.commit();
    }
    catch (const exception& e)
    {
        cerr << "\nMusic Search Error: "
            << e.what() << '\n';
    }
}

int main()
{
    try
    {
        pqxx::connection conn(
            "host=localhost "
            "port=5432 "
            "dbname=music_analytics "
            "user=postgres "
            "password=12345"
        );

        cout << "\n==================================\n";
        cout << "      MUSIC ANALYTICS SYSTEM\n";
        cout << "==================================\n";

        cout << "Database connected successfully!\n";

        int choice = 0;

        do
        {
            cout << "\n========== MAIN MENU ==========\n";
            cout << "1. Popularity Analysis\n";
            cout << "2. Genre Analysis\n";
            cout << "3. Music Search\n";
            cout << "4. Artist Analytics\n";
            cout << "5. Exit\n";
            cout << "================================\n";

            cout << "Enter your choice: ";

            if (!(cin >> choice))
            {
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );

                cout << "\nInvalid input! Enter a number.\n";
                continue;
            }

            switch (choice)
            {
            case 1:
                popularityAnalysis(conn);
                break;

            case 2:
                genreAnalysis(conn);
                break;

            case 3:
                musicSearch(conn);
                break;

            case 4:
                artistAnalytics(conn);
                break;

            case 5:
                cout << "\nExiting Music Analytics System...\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
            }

        } while (choice != 5);
    }
    catch (const exception& e)
    {
        cerr << "\nDatabase Error: "
            << e.what() << '\n';

        return 1;
    }

    return 0;
}

