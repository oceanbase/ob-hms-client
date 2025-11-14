#!/bin/bash
CUR_DIR=$(dirname $(readlink -f "$0"))
TOP_DIR=$CUR_DIR/..
PROJECT_DIR=${1:-"$TOP_DIR"}
PROJECT_NAME=${2:-"devdeps-hms-client"}
VERSION=${3:-"1.0.0"}
RELEASE=${4:-"1"}

# prepare building environment
ID=$(grep -Po '(?<=^ID=).*' /etc/os-release | tr -d '"')
ob_build_spec=${PROJECT_NAME}.spec

echo "[BUILD] args: CURDIR=${CUR_DIR} PROJECT_NAME=${PROJECT_NAME} VERSION=${VERSION} RELEASE=${RELEASE}"
# prepare rpm build dirs
echo "[BUILD] create tmp dirs...TMP_DIR=${TMP_DIR}"
TMP_DIR=${TOP_DIR}/${PROJECT_NAME}-tmp.$$
rm -rf $TMP_DIR
mkdir -p $TMP_DIR/{BUILD,RPMS,SOURCES,SPECS,SRPMS}

# build rpm
cd $CUR_DIR
export PROJECT_NAME=${PROJECT_NAME}
export VERSION=${VERSION}
export RELEASE=${RELEASE}

echo "[BUILD] make rpms... spec_file=${ob_build_spec}"
rpmbuild -ba --define "_topdir ${TMP_DIR}" --define "version ${VERSION}" --define "release ${RELEASE}" $ob_build_spec || exit 1
echo "[BUILD] make rpms done."

find ${TMP_DIR}/RPMS/ -name "*.rpm" -exec mv '{}' $CUR_DIR \; || exit 2
rm -rf ${TMP_DIR}
