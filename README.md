# Music Analytics and Management System

A C++ and PostgreSQL-based Music Analytics and Management System that analyses music datasets through SQL queries and database operations. The project integrates C++ with PostgreSQL using the libpqxx library to perform music searches and generate analytical insights.

## Project Overview

This project focuses on applying SQL concepts and integrating database operations with C++.

It provides a console-based interface to explore music data, analyse track popularity, evaluate genre performance and understand artist statistics.

## Technologies Used

- **Programming Language:** C++
- **Database:** PostgreSQL
- **Database Connectivity:** libpqxx
- **SQL:** PostgreSQL
- **IDE:** Visual Studio Community

## Features

### 1. Popularity Analysis

Analyses track popularity and album performance using SQL queries.

- Top 10 most popular tracks.
- Top 10 least popular tracks.
- Overall popularity statistics:
  - Total tracks
  - Average popularity
  - Highest popularity
  - Lowest popularity
- Popularity classification:
  - High Popularity
  - Medium Popularity
  - Low Popularity
- Percentage distribution of popularity categories.
- Top 10 albums based on average track popularity.

### 2. Genre Analysis

Evaluates music characteristics across different genres.

- Total tracks per genre.
- Average popularity.
- Average energy.
- Average danceability.
- Average tempo.
- Average valence.
- Average acousticness.
- Average instrumentalness.
- Average speechiness.
- Average loudness.
- Identifies the top-performing genre by selected metrics.

### 3. Music Search

Provides keyword-based music searches.

- Search by track name.
- Search by artist.
- Search by genre.
- Case-insensitive keyword matching.
- Displays matching tracks with relevant details.
- Sorts results by popularity.

### 4. Artist Analytics

Explores artist performance and collaborations.

- Top 10 artists by track count.
- Top 10 artists by average popularity.
- Artist collaboration analysis.
- Identifies artist pairs with the highest number of collaborations.

## SQL Concepts Applied

This project demonstrates practical applications of:

- SELECT, WHERE and ORDER BY
- GROUP BY and HAVING
- Aggregate functions: COUNT(), AVG(), MAX(), MIN()
- CASE statements
- Subqueries
- Common Table Expressions (CTEs)
- Window functions
- RANK()
- CROSS JOIN LATERAL
- String functions and array operations
- Self JOIN
- Table relationships and foreign keys

## Database Structure

The project uses a relational database in PostgreSQL.

Main tables:

- `raw_spotify_tracks` – Original imported dataset.
- `tracks` – Stores track information and audio features.
- `genre` – Stores unique genre information.
- `track_genres` – Connects tracks with their respective genres.

## Project Architecture

1. Music dataset is imported into PostgreSQL.
2. Data is organised into relational tables.
3. SQL queries perform analytical operations.
4. C++ connects to PostgreSQL through libpqxx.
5. Users interact with the system through a console-based menu.
6. Query results are retrieved and displayed in the console.

## Screenshots

Screenshots of the console interface and implemented modules are included below.

### Main Menu
![Main Menu](user-interface/Screenshot%202026-12-31%20002850.png)

### Music Search
![Music Search](user-interface/Screenshot%202026-12-31%20002915.png)

### Popularity Analysis
![Popularity Analysis](user-interface/Screenshot%202026-12-31%20003320.png)

### Genre Analysis
![Genre Analysis](user-interface/Screenshot%202026-12-31%20003245.png)

### Artist Analytics
![Artist Analytics](user-interface/Screenshot%202026-12-31%20003320.png)

## How to Run

### Prerequisites

- Visual Studio Community
- PostgreSQL
- libpqxx
- A configured PostgreSQL database

### Steps

1. Clone this repository.
2. Create the PostgreSQL database.
3. Import and prepare the required music dataset.
4. Configure the database connection in the C++ source code.
5. Open the Visual Studio project.
6. Build and run the application.

**Note:** Configure your own database credentials. Do not upload passwords or other sensitive connection details to GitHub.

## Dataset Source
**Dataset Links:**
- [Hugging Face](https://huggingface.co/datasets/maharshipandya/spotify-tracks-dataset)
The dataset is used for educational purposes and SQL-based music data analysis. The original dataset is not included in this repository.


## Learning Outcomes

Through this project, I gained practical experience in:

- Writing and optimising SQL queries.
- Applying aggregate and window functions.
- Designing relational database structures.
- Understanding joins and relationships.
- Integrating C++ with PostgreSQL.
- Using parameterised queries with libpqxx.
- Retrieving and processing database results in C++.

## Author
NAME: Siva Ganapathy Velu T K
gmail:ganapathyvelusiva@gmail.com

Developed as a hands-on project to strengthen SQL, database management and C++ programming skills.
