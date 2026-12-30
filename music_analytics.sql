
CREATE TABLE music_analytics
(
  
  track_id VARCHAR(50),
  artists TEXT,
  album_name TEXT,
  track_name TEXT,
  popularity BIGINT ,
  duration_ms BIGINT,
  explicit BOOLEAN,
  danceability DOUBLE PRECISION,
  energy DOUBLE PRECISION,
  key INTEGER ,
  loudness DOUBLE PRECISION,
  mode INTEGER  ,
  speechiness DOUBLE PRECISION,
  acousticness DOUBLE PRECISION,
  instrumentalness DOUBLE PRECISION,
  liveness DOUBLE PRECISION,
  valence DOUBLE PRECISION,
  tempo DOUBLE PRECISION,
  time_signature INT ,
  track_genre TEXT
  
  
)


select album_name ,count(*)
from raw_spotify_tracks

group by album_name
order by album_name


select 
 track_id,
 track_name,
 album_name,
 artists,
 track_genre
from raw_spotify_tracks

where album_name = '''Til the End'
order by artists, track_name;


select 
 album_name,
 artists,
 count(*)
 from 
 raw_spotify_tracks

 where album_name = '''Til the End'
 group by album_name,artists


select *
from raw_spotify_tracks
where 
track_id IN
(select 
 track_id
from raw_spotify_tracks
group by track_id
having count(*)>1)
order by track_id ASC


SELECT
    track_id,
    COUNT(*) AS total_records,
    COUNT(DISTINCT track_name) AS different_names,
    COUNT(DISTINCT artists) AS different_artists,
    COUNT(DISTINCT album_name) AS different_albums,
    COUNT(DISTINCT popularity) AS different_popularity,
    COUNT(DISTINCT duration_ms) AS different_durations,
    COUNT(DISTINCT track_genre) AS different_genres
FROM raw_spotify_tracks
GROUP BY track_id
HAVING COUNT(*) > 1
ORDER BY track_id;


SELECT COUNT(DISTINCT track_id) as unique_track_id,
 COUNT(DISTINCT track_genre) as unique_genre
FROM raw_spotify_tracks


CREATE TABLE track_genres(
  track_id VARCHAR(50),
  genre_id INTEGER,

  PRIMARY KEY(track_id , genre_id)
  );
)

SELECT 
track_id,
COUNT(distinct TRACK_name)  AS NAMES,
COUNT(DISTINCT artists) AS artists,
COUNT(DISTINCT album_name) AS albums,
COUNT(DISTINCT popularity) AS popularity_values,
COUNT(DISTINCT duration_ms) AS duration_values
from raw_spotify_tracks
group by track_id
having count(distinct TRACK_name)>1
or count(distinct artists)>1
or count(distinct album_name)>1
or count(distinct duration_ms)>1
or count(distinct explicit)>1
or count(distinct danceability)>1
or count(distinct energy)>1
or count(distinct key)>1
or count(distinct loudness)>1
or count(distinct mode)>1
or count(distinct speechiness)>1
or count(distinct acousticness)>1
or count(distinct instrumentalness)>1
or count(distinct liveness)>1
or count(distinct valence)>1
or count(distinct tempo)>1
or count(distinct time_signature)>1
or count(distinct track_genre)>1


CREATE TABLE tracks (
    track_id VARCHAR(50) PRIMARY KEY,
    track_name TEXT,
    popularity INTEGER,
    duration_ms BIGINT,
    explicit BOOLEAN,
    danceability DOUBLE PRECISION,
    energy DOUBLE PRECISION,
    key INTEGER,
    loudness DOUBLE PRECISION,
    mode INTEGER,
    speechiness DOUBLE PRECISION,
    acousticness DOUBLE PRECISION,
    instrumentalness DOUBLE PRECISION,
    liveness DOUBLE PRECISION,
    valence DOUBLE PRECISION,
    tempo DOUBLE PRECISION,
    time_signature INTEGER
);

insert into tracks
(
 track_id,
    track_name,
    popularity,
    duration_ms,
    explicit,
    danceability,
    energy,
    key,
    loudness,
    mode,
    speechiness,
    acousticness,
    instrumentalness,
    liveness,
    valence,
    tempo,
    time_signature
)

SELECT 
  track_id,
    MAX(track_name),
    MAX(popularity),
    MAX(duration_ms),
    bool_or(explicit),
    MAX(danceability),
    MAX(energy),
    MAX(key),
    MAX(loudness),
    MAX(mode),
    MAX(speechiness),
    MAX(acousticness),
    MAX(instrumentalness),
    MAX(liveness),
    MAX(valence),
    MAX(tempo),
    MAX(time_signature)
from raw_spotify_tracks
group by track_id

ALTER TABLE TRACKS
ADD COLUMN artists TEXT,
ADD COLUMN album_name TEXT;

INSERT INTO tracks
(
  artists,
  album_name
)

UPDATE tracks AS t
SET
 artists = r.artists,
 album_name = r.album_name

FROM
(
  SELECT 
  track_id,
  max(artists) as artists ,
  max(album_name) as album_name
  from raw_spotify_tracks
  group by track_id
  
) as r
where t.track_id = r.track_id

select * from tracks

CREATE TABLE genre
(
 genre_id SERIAL primary key,
 genre_name VARCHAR(100) UNIQUE NOT NULL
 
);



INSERT INTO genre
(genre_name)

  select distinct track_genre
  from raw_spotify_tracks
  where track_genre is not null;




insert into track_genres
(track_id , genre_id)
(
  select distinct 
  track_id,
  genre_id
  from raw_spotify_tracks r
  join genre g
  on r.track_genre = g.genre_name
)


select 

 track_name,
 genre_name

 from track_genres as tg
 join tracks as t
 on t.track_id = tg.track_id

 join genre as g
 on g.genre_id = tg.genre_id
 LIMIT 20;


 ALTER TABLE track_genres
 ADD CONSTRAINT track_id_fk
 FOREIGN KEY (track_id)  REFERENCES tracks(track_id);

 
 ALTER TABLE track_genres
 ADD CONSTRAINT genre_id_fk
 FOREIGN KEY (genre_id)  REFERENCES genre(genre_id);


 SELECT  track_id,
 track_name,popularity
 from tracks
 order by popularity DESC
 LIMIT 10

SELECT
    g.genre_name,

    COUNT(DISTINCT t.track_id) AS total_tracks,

    ROUND(AVG(t.popularity), 2) AS avg_popularity,
    ROUND(AVG(t.energy)::numeric, 2) AS avg_energy,
    ROUND(AVG(t.danceability)::numeric, 2) AS avg_danceability,
    ROUND(AVG(t.tempo)::numeric, 2) AS avg_tempo,
    ROUND(AVG(t.valence)::numeric, 2) AS avg_valence,
    ROUND(AVG(t.acousticness)::numeric, 2) AS avg_acousticness,
    ROUND(AVG(t.instrumentalness)::numeric, 2) AS avg_instrumentalness,
    ROUND(AVG(t.speechiness)::numeric, 2) AS avg_speechiness,
    ROUND(AVG(t.loudness)::numeric, 2) AS avg_loudness

FROM tracks AS t

JOIN track_genres AS tg
    ON t.track_id = tg.track_id

JOIN genre AS g
    ON tg.genre_id = g.genre_id

GROUP BY g.genre_id, g.genre_name

ORDER BY avg_popularity DESC;


WITH genre_metrics AS(
    SELECT
        g.genre_id,
        g.genre_name,
        AVG(t.popularity)::numeric AS avg_popularity,
        AVG(t.energy)::numeric AS avg_energy,
        AVG(t.danceability)::numeric AS avg_danceability
    FROM tracks t
    JOIN track_genres tg
        ON t.track_id = tg.track_id
    JOIN genre g
        ON g.genre_id = tg.genre_id
    GROUP BY g.genre_id, g.genre_name
),
	
metric_ranking as (
 SELECT 
    m.metric_name,
	gm.genre_name,
	m.metric_value,

	RANK() OVER (PARTITION BY m.metric_name
	order by m.metric_value DESC)
 AS metric_rank

FROM 
genre_metrics gm 

CROSS JOIN LATERAL(
   VALUES
    ('Popularity', gm.avg_popularity),
	('Energy',gm.avg_energy),
	('Danceability',gm.avg_danceability)
	
) AS m(metric_name, metric_value)
)
SELECT
    metric_name,
    genre_name,
    ROUND(metric_value, 2) AS average_value
FROM metric_ranking
WHERE metric_rank = 1
ORDER BY metric_name;



SELECT
  track_id,
  track_name,
  artists,
  album_name,
  popularity
FROM tracks
WHERE track_name ILIKE '%love%'
ORDER BY popularity DESC
LIMIT 20



SELECT
    track_id,
    track_name,
    artists,
    album_name,
    popularity
FROM tracks
WHERE artists ILIKE '%Ernest Tubb%'
ORDER BY popularity DESC
LIMIT 20;


SELECT
    t.track_id,
    t.track_name,
    t.artists,
    g.genre_name,
    t.popularity
FROM tracks AS t
JOIN track_genres AS tg
    ON t.track_id = tg.track_id
JOIN genre AS g
    ON tg.genre_id = g.genre_id
WHERE g.genre_name ILIKE '%rock%'
ORDER BY t.popularity DESC
LIMIT 20;

SELECT
    track_id,
    track_name,
    popularity
FROM tracks
WHERE popularity IS NOT NULL
ORDER BY popularity DESC
LIMIT 10;

SELECT
    track_id,
    track_name,
    popularity
FROM tracks
WHERE popularity IS NOT NULL
ORDER BY popularity ASC
LIMIT 10;
SELECT
    album_name,
    COUNT(*) AS total_tracks,
    ROUND(AVG(popularity)::numeric, 2) AS avg_popularity
FROM tracks
WHERE album_name IS NOT NULL
AND popularity IS NOT NULL
GROUP BY album_name
HAVING COUNT(*) >= 2
ORDER BY avg_popularity DESC
LIMIT 10;

SELECT
    COUNT(popularity),
    ROUND(AVG(popularity)::numeric, 2),
    MAX(popularity),
    MIN(popularity)
FROM tracks;


WITH popularity_classification AS (
    SELECT
        track_id,
        CASE
            WHEN popularity IS NULL THEN 'Unknown'
            WHEN popularity >= 70 THEN 'High Popularity'
            WHEN popularity >= 40 THEN 'Medium Popularity'
            ELSE 'Low Popularity'
        END AS popularity_category
    FROM tracks
)

SELECT
    popularity_category,
    COUNT(*) AS track_count,
    ROUND(
        COUNT(*) * 100.0 / SUM(COUNT(*)) OVER(),
        2
    ) AS percentage
FROM popularity_classification
GROUP BY popularity_category
ORDER BY track_count DESC;

SELECT 
  TRIM(a.artist_name) AS artist_name,
  COUNT(DISTINCT t.track_id) as track_count
FROM TRACKS as t
CROSS JOIN LATERAL
UNNEST(STRING_TO_ARRAY(t.artists,';'))
AS a(artist_name)
WHERE t.artists is not null
and TRIM(a.artist_name) <>  ''
group by  TRIM(a.artist_name)
order by track_count DESC
LIMIT 10;
 


SELECT 
 TRIM(a.artist_name) as artist_name,
 COUNT(DISTINCT t.track_id) AS track_count,
 ROUND(AVG(t.popularity)::numeric,2) as avg_popularity
 from tracks as t
 cross join lateral

   unnest(string_to_array(t.artists,';')) as a(artist_name)
 WHERE t.artists IS NOT NULL
 AND TRIM(a.artist_name) <> ''
 group by trim(artist_name)
 order by avg_popularity DESC
 LIMIT 10;

WITH track_artist AS (
    SELECT DISTINCT
        TRIM(a.artist_name) AS artist_name,
        t.track_id,
        t.track_name,
        t.popularity
    FROM tracks AS t
    CROSS JOIN LATERAL
        UNNEST(STRING_TO_ARRAY(t.artists, ';')) AS a(artist_name)
    WHERE t.artists IS NOT NULL
      AND TRIM(a.artist_name) <> ''
),

collaboration  AS
(
   SELECT 
      a1.artist_name as artist_1,
	  a2.artist_name as artist_2,
	  a1.track_id
   FROM track_artist AS a1
   join track_artist as a2
   on a1.track_id = a2.track_id
   and a1.artist_name< a2.artist_name
)

SELECT 
  artist_1,
  artist_2,
  COUNT(distinct track_id) AS collaboration_count
from collaboration
group by artist_1,artist_2
order by collaboration_count DESC
limit 10