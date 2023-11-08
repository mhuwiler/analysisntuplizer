#!/bin/bash

# from https://stackoverflow.com/questions/53837426/gitlab-how-can-i-programatically-download-the-artifacts-issued-at-end-of-ci-pip

GITLAB_URL="https://gitlab.cern.ch"
GITLAB_ARTIFACT_TOKEN=$(echo $CITOKEN | base64 -d )
group="mhuwiler"
project="EXOVVNtuplizerRunII"
branch="majorRefactoring"
job="26662974"

outZipFile="$project.zip"
outHeadersFile="$outZipFile.httpheaders"

etagArgs=()
# The following is unfortunately not yet supported by GitLab; the returned Etag never changes:
#if [[ -f "$outHeadersFile" ]] && [[ -f "$outZipFile" ]]; then
#  etag=$(grep etag < "$outHeadersFile" | cut -f2 -d' ')
#  if [[ -n "$etag" ]]; then
#    etagArgs=("--header" "If-None-Match: $etag")
#    echo "using etag: $etag"
#  fi
#fi

response=$(curl "$GITLAB_URL/api/v4/projects/${group}%2F${project}/jobs/artifacts/$branch/download?job=$job" \
  --silent \
  -w "%{http_code}\n" \
  -D "$outHeadersFile" \
  -o "$outZipFile.tmp" \
  --header "PRIVATE-TOKEN: $GITLAB_ARTIFACT_TOKEN" \
  "${etagArgs[@]}")

if [[ "$response" == 4* ]] || [[ "$response" == 5* ]]; then
  echo "ERROR - Http status: $response"
  rm "$outZipFile.tmp"
  exit 1
elif [[ "$response" == 304 ]]; then
  echo "$project is up-to-date"
else
  echo "update $outZipFile"
  mv "$outZipFile.tmp" "$outZipFile"
fi
